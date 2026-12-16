#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gdbm.h>
#include "storage.h"

int db_save_account(const char *db_path, const Account *acc) {
    if (!db_path || !acc || acc->account_id[0] == '\0') return -1;

    GDBM_FILE dbf = gdbm_open((char *)db_path, 0, GDBM_WRCREAT, 0666, NULL);
    if (!dbf) return -1;

    datum key = { acc->account_id, (int)strlen(acc->account_id) + 1 };
    datum val = { (char *)acc, (int)sizeof(Account) };

    int res = gdbm_store(dbf, key, val, GDBM_REPLACE);
    gdbm_close(dbf);
    return res == 0 ? 0 : -1;
}

int db_get_account(const char *db_path, const char *account_id, Account *out_acc) {
    if (!db_path || !account_id || !out_acc) return -1;

    GDBM_FILE dbf = gdbm_open((char *)db_path, 0, GDBM_READER, 0666, NULL);
    if (!dbf) return -1;

    datum key = { (char *)account_id, (int)strlen(account_id) + 1 };
    datum val = gdbm_fetch(dbf, key);
    gdbm_close(dbf);

    if (!val.dptr) return -1;
    memcpy(out_acc, val.dptr, sizeof(Account));
    free(val.dptr);
    return 0;
}

int db_delete_account(const char *db_path, const char *account_id) {
    if (!db_path || !account_id) return -1;

    GDBM_FILE dbf = gdbm_open((char *)db_path, 0, GDBM_WRITER, 0666, NULL);
    if (!dbf) return -1;

    datum key = { (char *)account_id, (int)strlen(account_id) + 1 };
    int res = gdbm_delete(dbf, key);
    gdbm_close(dbf);
    return res == 0 ? 0 : -1;
}

void db_list_accounts(const char *db_path) {
    if (!db_path) return;

    GDBM_FILE dbf = gdbm_open((char *)db_path, 0, GDBM_READER, 0666, NULL);
    if (!dbf) {
        printf("No database records found at %s\n", db_path);
        return;
    }

    datum key = gdbm_firstkey(dbf);
    while (key.dptr) {
        datum val = gdbm_fetch(dbf, key);
        if (val.dptr) {
            Account *acc = (Account *)val.dptr;
            print_invoice(acc);
            free(val.dptr);
        }
        datum next = gdbm_nextkey(dbf, key);
        free(key.dptr);
        key = next;
    }
    gdbm_close(dbf);
}
