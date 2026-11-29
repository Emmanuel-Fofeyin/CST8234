/*******************************************************************************
 * File: display_account.c
 * Author: Emmanuel Fofeyin
 * Student Number: 041161315
 * Date: 2026-11-29
 * Description: Implements displaying an account's details, balance, type,
 *              and transaction history over a period of up to 30 days.
 ******************************************************************************/

#include <stdio.h>
#include <time.h>
#include "bank_system.h"

/* 30 days expressed in seconds for filtering recent transactions */
#define THIRTY_DAYS_SECONDS (30L * 24L * 60L * 60L)

/* Returns a read-only pointer to individual transaction slot idx (0..9) */
static const Transaction *get_const_tx_slot(const Account *acc, int idx) {
    switch (idx) {
        case 0: return &acc->tx_1;
        case 1: return &acc->tx_2;
        case 2: return &acc->tx_3;
        case 3: return &acc->tx_4;
        case 4: return &acc->tx_5;
        case 5: return &acc->tx_6;
        case 6: return &acc->tx_7;
        case 7: return &acc->tx_8;
        case 8: return &acc->tx_9;
        case 9: return &acc->tx_10;
        default: return NULL;
    }
}

/* Displays account holder info, balance, account type, and <=30-day transactions */
void display_account_details(BankSystem *sys) {
    Account *acc = select_account_interactive(sys);
    time_t now = time(NULL);
    int i;

    if (acc == NULL) {
        return;
    }

    printf("Account Details for account ID %d:\n", acc->account_id);
    printf("Name: %s\n", acc->holder_name);
    printf("Balance: $%.2f\n", acc->balance);
    printf("- Account Type: %s\n", account_type_to_string(acc->acc_type));
    printf("- Transaction History:\n");

    for (i = 0; i < acc->tx_count; i++) {
        const Transaction *tx = get_const_tx_slot(acc, i);
        if (tx != NULL && difftime(now, tx->epoch_time) <= (double)THIRTY_DAYS_SECONDS) {
            printf("- %s: $%.2f at %s\n", tx->type, tx->amount, tx->timestamp);
        }
    }
}