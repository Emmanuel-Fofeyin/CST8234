/*******************************************************************************
 * File: search_account.c
 * Author: Emmanuel Fofeyin
 * Student Number: 041161315
 * Date: 2026-11-29
 * Description: Implements searching through dynamically allocated Account
 *              pointers by account holder name and reporting position/details.
 ******************************************************************************/

#include <stdio.h>
#include <string.h>
#include "bank_system.h"

/* Traverses individual account pointers to locate an account holder by name */
void search_account_holder(BankSystem *sys) {
    char search_name[MAX_NAME_LEN];
    int i;
    int found = 0;

    printf("Enter account holder name to search: ");
    read_line(search_name, sizeof(search_name));

    for (i = 0; i < sys->count; i++) {
        Account **ptr_to_acc = get_account_slot_ptr(sys, i);
        if (ptr_to_acc != NULL && *ptr_to_acc != NULL) {
            Account *current_acc = *ptr_to_acc;
            if (strcmp(current_acc->holder_name, search_name) == 0) {
                /* Report 1-based position along with account ID and type */
                printf("Account holder found at position %d.\n", i + 1);
                printf("Account ID: %d\n", current_acc->account_id);
                printf("Account Type: %s\n", account_type_to_string(current_acc->acc_type));
                found = 1;
                break;
            }
        }
    }

    if (!found) {
        printf("Account holder not found.\n");
    }
}