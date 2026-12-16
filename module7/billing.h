#ifndef BILLING_H
#define BILLING_H

typedef struct {
    char account_id[32];
    char customer_name[64];
    int tier;               // 1 = Standard, 2 = Enterprise
    double cpu_hours;
    double mem_gb_hours;
    int storage_gb;         // Fractional GB rounded down
    double net_in_mb;       // Free per prompt
    double net_out_mb;      // Metered
} Account;

double calculate_bill(const Account *acc);
void print_invoice(const Account *acc);
void export_csv(const char *csv_path, const Account *acc);
void append_audit_log(const char *log_path, const char *msg);

#endif
