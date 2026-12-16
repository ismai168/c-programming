#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "billing.h"
#include "storage.h"
#include "net.h"

static void print_menu(void) {
    printf("\n=== Cloud Services Billing CLI ===\n");
    printf("1. Create / Update Account\n");
    printf("2. View Account Invoice\n");
    printf("3. List All Accounts\n");
    printf("4. Delete Account\n");
    printf("5. Export Account to CSV\n");
    printf("6. Start UDP Metering Listener\n");
    printf("0. Exit\n");
    printf("Choice: ");
}

static void read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin)) {
        buf[strcspn(buf, "\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

int main(int argc, char **argv) {
    const char *db_path = "billing.gdbm";
    const char *log_path = "billing.log";
    const char *csv_path = "invoices.csv";
    int port = 9090;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--db") == 0 && i + 1 < argc) {
            db_path = argv[++i];
        } else if (strcmp(argv[i], "--log") == 0 && i + 1 < argc) {
            log_path = argv[++i];
        } else if (strcmp(argv[i], "--port") == 0 && i + 1 < argc) {
            port = atoi(argv[++i]);
        }
    }

    char line[128];
    while (1) {
        print_menu();
        read_line(line, sizeof(line));
        int choice = atoi(line);

        if (choice == 0) {
            append_audit_log(log_path, "Exited application");
            break;
        } else if (choice == 1) {
            Account acc;
            memset(&acc, 0, sizeof(acc));
            printf("Account ID: ");
            read_line(acc.account_id, sizeof(acc.account_id));
            printf("Customer Name: ");
            read_line(acc.customer_name, sizeof(acc.customer_name));
            printf("Tier (1=Standard, 2=Enterprise): ");
            read_line(line, sizeof(line));
            acc.tier = atoi(line);

            double raw_storage = 0.0;
            printf("CPU Hours: ");
            read_line(line, sizeof(line));
            acc.cpu_hours = atof(line);

            printf("Memory GB-Hours: ");
            read_line(line, sizeof(line));
            acc.mem_gb_hours = atof(line);

            printf("Storage GB (fractional rounded down): ");
            read_line(line, sizeof(line));
            raw_storage = atof(line);
            acc.storage_gb = raw_storage > 0.0 ? (int)raw_storage : 0;

            printf("Network Inbound MB (free): ");
            read_line(line, sizeof(line));
            acc.net_in_mb = atof(line);

            printf("Network Outbound MB: ");
            read_line(line, sizeof(line));
            acc.net_out_mb = atof(line);

            if (db_save_account(db_path, &acc) == 0) {
                printf("Saved account %s.\n", acc.account_id);
                append_audit_log(log_path, "Saved/updated account");
            } else {
                printf("Failed to save account.\n");
            }
        } else if (choice == 2) {
            char id[32];
            Account acc;
            printf("Account ID: ");
            read_line(id, sizeof(id));
            if (db_get_account(db_path, id, &acc) == 0) {
                print_invoice(&acc);
            } else {
                printf("Account not found.\n");
            }
        } else if (choice == 3) {
            db_list_accounts(db_path);
        } else if (choice == 4) {
            char id[32];
            printf("Account ID to delete: ");
            read_line(id, sizeof(id));
            if (db_delete_account(db_path, id) == 0) {
                printf("Deleted %s.\n", id);
                append_audit_log(log_path, "Deleted account");
            } else {
                printf("Could not delete account.\n");
            }
        } else if (choice == 5) {
            char id[32];
            Account acc;
            printf("Account ID to export: ");
            read_line(id, sizeof(id));
            if (db_get_account(db_path, id, &acc) == 0) {
                export_csv(csv_path, &acc);
                printf("Exported %s to %s.\n", id, csv_path);
                append_audit_log(log_path, "Exported account to CSV");
            } else {
                printf("Account not found.\n");
            }
        } else if (choice == 6) {
            start_udp_ingest_server(port, db_path, log_path);
        } else {
            printf("Invalid option.\n");
        }
    }

    return 0;
}
