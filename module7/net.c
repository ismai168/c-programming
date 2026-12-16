#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include "net.h"
#include "storage.h"
#include "billing.h"

int start_udp_ingest_server(int port, const char *db_path, const char *log_path) {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        return -1;
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons((uint16_t)port);

    if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        close(sockfd);
        return -1;
    }

    printf("UDP metering listener running on port %d (press Ctrl+C to stop)...\n", port);
    append_audit_log(log_path, "UDP ingest server started");

    char buf[512];
    while (1) {
        struct sockaddr_in cliaddr;
        socklen_t len = sizeof(cliaddr);
        ssize_t n = recvfrom(sockfd, buf, sizeof(buf) - 1, 0,
                             (struct sockaddr *)&cliaddr, &len);
        if (n <= 0) continue;
        buf[n] = '\0';

        char acct_id[32];
        double cpu, mem, storage_raw, net_in, net_out;
        int parsed = sscanf(buf, "%31s %lf %lf %lf %lf %lf",
                            acct_id, &cpu, &mem, &storage_raw, &net_in, &net_out);
        if (parsed == 6) {
            Account acc;
            if (db_get_account(db_path, acct_id, &acc) != 0) {
                memset(&acc, 0, sizeof(acc));
                snprintf(acc.account_id, sizeof(acc.account_id), "%s", acct_id);
                snprintf(acc.customer_name, sizeof(acc.customer_name), "Metered Customer");
                acc.tier = 1;
            }
            acc.cpu_hours += cpu;
            acc.mem_gb_hours += mem;
            int extra_gb = (storage_raw > 0.0) ? (int)storage_raw : 0; // Fractional GB rounded down
            acc.storage_gb += extra_gb;
            acc.net_in_mb += net_in;
            acc.net_out_mb += net_out;

            if (db_save_account(db_path, &acc) == 0) {
                printf("Ingested usage for %s -> New Bill: $%.2f\n",
                       acc.account_id, calculate_bill(&acc));
                append_audit_log(log_path, "Ingested UDP usage record");
            }
        } else {
            printf("Ignored malformed packet: %s\n", buf);
        }
    }

    close(sockfd);
    return 0;
}
