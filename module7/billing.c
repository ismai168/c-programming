#include <stdio.h>
#include <time.h>
#include "billing.h"

double calculate_bill(const Account *acc) {
    if (!acc) return 0.0;

    // Example rates (adjust to whatever fits your design)
    double cpu_rate = (acc->tier == 2) ? 0.04 : 0.05;
    double mem_rate = (acc->tier == 2) ? 0.008 : 0.01;
    double storage_rate = (acc->tier == 2) ? 0.08 : 0.10;
    double net_out_rate = (acc->tier == 2) ? 0.015 : 0.02;

    int billed_storage_gb = acc->storage_gb < 0 ? 0 : acc->storage_gb;
    double billed_out_mb = acc->net_out_mb < 0.0 ? 0.0 : acc->net_out_mb;

    double cpu_cost = acc->cpu_hours * cpu_rate;
    double mem_cost = acc->mem_gb_hours * mem_rate;
    double storage_cost = billed_storage_gb * storage_rate;
    double net_cost = billed_out_mb * net_out_rate; // net_in_mb is free

    return cpu_cost + mem_cost + storage_cost + net_cost;
}

void print_invoice(const Account *acc) {
    if (!acc) return;
    double total = calculate_bill(acc);
    printf("----------------------------------------\n");
    printf("Account ID : %s\n", acc->account_id);
    printf("Customer   : %s (Tier %d)\n", acc->customer_name, acc->tier);
    printf("CPU Hours  : %.2f | Mem GB-Hrs: %.2f\n", acc->cpu_hours, acc->mem_gb_hours);
    printf("Storage    : %d GB (floored)\n", acc->storage_gb);
    printf("Network    : %.2f MB in (FREE) | %.2f MB out\n", acc->net_in_mb, acc->net_out_mb);
    printf("Total Bill : $%.2f\n", total);
}

void export_csv(const char *csv_path, const Account *acc) {
    if (!csv_path || !acc) return;
    FILE *fp = fopen(csv_path, "a");
    if (!fp) {
        perror("Failed to open CSV file");
        return;
    }
    fprintf(fp, "%s,%s,%d,%.2f,%.2f,%d,%.2f,%.2f,%.2f\n",
            acc->account_id,
            acc->customer_name,
            acc->tier,
            acc->cpu_hours,
            acc->mem_gb_hours,
            acc->storage_gb,
            acc->net_in_mb,
            acc->net_out_mb,
            calculate_bill(acc));
    fclose(fp);
}

void append_audit_log(const char *log_path, const char *msg) {
    if (!log_path || !msg) return;
    FILE *fp = fopen(log_path, "a");
    if (!fp) return;

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char buf[32] = "unknown-time";
    if (tm_info) {
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);
    }
    fprintf(fp, "[%s] %s\n", buf, msg);
    fclose(fp);
}
