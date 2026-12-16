#ifndef STORAGE_H
#define STORAGE_H

#include "billing.h"

int db_save_account(const char *db_path, const Account *acc);
int db_get_account(const char *db_path, const char *account_id, Account *out_acc);
int db_delete_account(const char *db_path, const char *account_id);
void db_list_accounts(const char *db_path);

#endif
