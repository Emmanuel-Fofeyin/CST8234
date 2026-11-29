/*******************************************************************************
 * File: transactions.c
 * Author: Emmanuel Fofeyin
 * Student Number: 041161315
 * Date: 2026-11-29
 * Description: Implements account lookup/selection helpers, deposit and
 *              withdrawal operations, ReadiLine withdrawal restriction,
 *              insufficient-funds validation, and transaction recording.
 ******************************************************************************/

#include <stdio.h>
#include <string.h>
#include "bank_system.h"

/* Returns the address of individual Account pointer slot i (0..9) */
Account **get_account_slot_ptr(BankSystem *sys, int index) {
    switch (index) {
        case 0: return &sys->acc1;
        case 1: return &sys->acc2;
        case 2: return &sys->acc3;
        case 3: return &sys->acc4;
        case 4: return &sys->acc5;
        case 5: return &sys->acc6;
        case 6: return &sys->acc7;
        case 7: return &sys->acc8;
        case 8: return &sys->acc9;
        case 9: return &sys->acc10;
        default: return NULL;
    }
}

/* Returns the address of individual Transaction slot tx_index (0..9) on an Account */
static Transaction *get_tx_slot_ptr(Account *acc, int tx_index) {
    switch (tx_index) {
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

/* Appends a transaction record with type, amount, and current timestamp */
int record_transaction(Account *acc, const char *tx_type, double amount) {
    Transaction *slot;
    if (acc == NULL) {
        return 0;
    }
    if (acc->tx_count >= 10) {
        printf("Error: Transaction history limit reached for this account.\n");
        return 0;
    }
    slot = get_tx_slot_ptr(acc, acc->tx_count);
    if (slot == NULL) {
        printf("Error: Memory allocation failed.\n");
        return 0;
    }
    strncpy(slot->type, tx_type, MAX_TYPE_LEN - 1);
    slot->type[MAX_TYPE_LEN - 1] = '\0';
    slot->amount = amount;
    get_current_timestamp(slot->timestamp, sizeof(slot->timestamp), &slot->epoch_time);
    acc->tx_count++;
    return 1;
}

/* Checks if a holder name already appeared earlier in the account slots */
static int is_holder_already_listed(BankSystem *sys, int current_idx, const char *name) {
    int j;
    for (j = 0; j < current_idx; j++) {
        Account **prev_slot = get_account_slot_ptr(sys, j);
        if (prev_slot != NULL && *prev_slot != NULL &&
            strcmp((*prev_slot)->holder_name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Prompts user to pick among distinct account holders */
static int select_holder_name(BankSystem *sys, char *chosen_name, size_t size) {
    int i;
    int distinct_count = 0;
    int choice;
    int matched_idx = 0;

    if (sys->count == 0) {
        printf("No accounts available.\n");
        return 0;
    }

    printf("Available accounts are:");
    for (i = 0; i < sys->count; i++) {
        Account **slot = get_account_slot_ptr(sys, i);
        if (slot != NULL && *slot != NULL &&
            !is_holder_already_listed(sys, i, (*slot)->holder_name)) {
            distinct_count++;
            printf(" %d) %s", distinct_count, (*slot)->holder_name);
        }
    }
    printf(". Enter your account choice: ");

    if (scanf("%d", &choice) != 1 || choice < 1 || choice > distinct_count) {
        clear_input_buffer();
        printf("Invalid account choice.\n");
        return 0;
    }
    clear_input_buffer();

    distinct_count = 0;
    for (i = 0; i < sys->count; i++) {
        Account **slot = get_account_slot_ptr(sys, i);
        if (slot != NULL && *slot != NULL &&
            !is_holder_already_listed(sys, i, (*slot)->holder_name)) {
            distinct_count++;
            if (distinct_count == choice) {
                matched_idx = i;
                break;
            }
        }
    }

    {
        Account **selected = get_account_slot_ptr(sys, matched_idx);
        strncpy(chosen_name, (*selected)->holder_name, size - 1);
        chosen_name[size - 1] = '\0';
    }
    return 1;
}

/* Prompts user to select a holder and then choose one of that holder's accounts */
Account *select_account_interactive(BankSystem *sys) {
    char holder_name[MAX_NAME_LEN];
    int i;
    int match_count = 0;
    int choice;
    int current_match = 0;

    if (!select_holder_name(sys, holder_name, sizeof(holder_name))) {
        return NULL;
    }

    /* Count matching accounts for the selected holder */
    for (i = 0; i < sys->count; i++) {
        Account **slot = get_account_slot_ptr(sys, i);
        if (slot != NULL && *slot != NULL &&
            strcmp((*slot)->holder_name, holder_name) == 0) {
            match_count++;
        }
    }

    printf("Available accounts of %s are:", holder_name);
    current_match = 0;
    for (i = 0; i < sys->count; i++) {
        Account **slot = get_account_slot_ptr(sys, i);
        if (slot != NULL && *slot != NULL &&
            strcmp((*slot)->holder_name, holder_name) == 0) {
            current_match++;
            printf(" %d) %s", current_match, account_type_to_string((*slot)->acc_type));
        }
    }
    printf(". Enter your account choice: ");

    if (scanf("%d", &choice) != 1 || choice < 1 || choice > match_count) {
        clear_input_buffer();
        printf("Invalid account choice.\n");
        return NULL;
    }
    clear_input_buffer();

    /* Return the pointer to the chosen account */
    current_match = 0;
    for (i = 0; i < sys->count; i++) {
        Account **slot = get_account_slot_ptr(sys, i);
        if (slot != NULL && *slot != NULL &&
            strcmp((*slot)->holder_name, holder_name) == 0) {
            current_match++;
            if (current_match == choice) {
                return *slot;
            }
        }
    }

    return NULL;
}

/* Handles depositing a positive amount into a chosen account */
void deposit_money(BankSystem *sys) {
    Account *acc = select_account_interactive(sys);
    double amount;

    if (acc == NULL) {
        return;
    }

    printf("Enter deposit amount: ");
    if (scanf("%lf", &amount) != 1) {
        clear_input_buffer();
        printf("Error: Invalid deposit amount.\n");
        return;
    }
    clear_input_buffer();

    if (amount <= 0.0) {
        printf("Error: Deposit amount must be positive.\n");
        return;
    }

    if (!record_transaction(acc, "Deposit", amount)) {
        return;
    }

    acc->balance += amount;
    printf("Deposited $%.2f to account ID %d. New balance: $%.2f.\n",
           amount, acc->account_id, acc->balance);
}

/* Handles withdrawing funds while blocking Readiline and checking balance */
void withdraw_money(BankSystem *sys) {
    double amount;
    Account *acc;

    if (sys->count == 0) {
        printf("No accounts available.\n");
        return;
    }

    printf("Enter withdrawal amount: ");
    if (scanf("%lf", &amount) != 1) {
        clear_input_buffer();
        printf("Error: Invalid withdrawal amount.\n");
        return;
    }
    clear_input_buffer();

    if (amount <= 0.0) {
        printf("Error: Withdrawal amount must be positive.\n");
        return;
    }

    acc = select_account_interactive(sys);
    if (acc == NULL) {
        return;
    }

    /* Withdrawals are not permitted on Readiline accounts */
    if (acc->acc_type == ACC_READILINE) {
        printf("Error: Can't withdraw money from Readiline.\n");
        return;
    }

    /* Ensure withdrawal does not exceed current balance */
    if (amount > acc->balance) {
        printf("Error: Insufficient funds.\n");
        return;
    }

    if (!record_transaction(acc, "Withdrawal", amount)) {
        return;
    }

    acc->balance -= amount;
    printf("Withdrawn $%.2f from account ID %d. New balance: $%.2f.\n",
           amount, acc->account_id, acc->balance);
}