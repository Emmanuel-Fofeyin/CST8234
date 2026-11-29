/*******************************************************************************
 * File: account_create.c
 * Author: Emmanuel Fofeyin
 * Student Number: 041161315
 * Date: 2026-11-29
 * Description: Implements account creation, input validation, unique 4-digit
 *              account ID generation, dynamic memory allocation with malloc,
 *              and shared input/timestamp/account-type helper functions.
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bank_system.h"

/* Discards leftover characters on stdin up to newline or EOF */
void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Consume remaining characters in current input line */
    }
}

/* Reads a full line safely and strips the trailing newline if present */
void read_line(char *buffer, size_t size) {
    size_t len;
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        /* Line exceeded buffer size; flush rest of line */
        clear_input_buffer();
    }
}

/* Converts an AccountType enum into its display string */
const char *account_type_to_string(AccountType type) {
    switch (type) {
        case ACC_CHEQUING:
            return "Chequing";
        case ACC_SAVINGS:
            return "Savings";
        case ACC_READILINE:
            return "Readiline";
        default:
            return "Chequing";
    }
}

/* Populates a formatted local timestamp and optionally returns epoch time */
void get_current_timestamp(char *buffer, size_t size, time_t *out_epoch) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    if (out_epoch != NULL) {
        *out_epoch = now;
    }
    if (tm_info != NULL) {
        strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
    } else {
        strncpy(buffer, "1970-01-01 00:00:00", size - 1);
        buffer[size - 1] = '\0';
    }
}

/* Ensures the account holder name is non-empty and not only spaces/tabs */
static int is_valid_name(const char *name) {
    size_t i;
    int has_non_space = 0;
    if (name == NULL || name[0] == '\0') {
        return 0;
    }
    for (i = 0; name[i] != '\0'; i++) {
        if (name[i] != ' ' && name[i] != '\t') {
            has_non_space = 1;
        }
    }
    return has_non_space;
}

/* Checks whether a 4-digit account ID is already assigned to an existing account */
static int is_id_used(BankSystem *sys, int id) {
    int i;
    for (i = 0; i < sys->count; i++) {
        Account **slot = get_account_slot_ptr(sys, i);
        if (slot != NULL && *slot != NULL && (*slot)->account_id == id) {
            return 1;
        }
    }
    return 0;
}

/* Generates a unique 4-digit account ID between 1000 and 9999 */
static int generate_unique_4digit_id(BankSystem *sys) {
    int candidate = 1000 + (rand() % 9000);
    int attempts = 0;
    while (is_id_used(sys, candidate) && attempts < 9000) {
        candidate = 1000 + ((candidate - 1000 + 1) % 9000);
        attempts++;
    }
    return candidate;
}

/* Prompts for account details, validates input, allocates Account, and logs initial deposit */
void create_account(BankSystem *sys) {
    char name[MAX_NAME_LEN];
    double initial_deposit;
    int type_choice;
    AccountType chosen_type;
    Account *new_acc;
    Account **target_slot;

    if (sys->count >= 10) {
        printf("Error: Maximum account limit (10) reached.\n");
        return;
    }

    /* Read and validate account holder name */
    printf("Enter account holder's name: ");
    read_line(name, sizeof(name));
    if (!is_valid_name(name)) {
        printf("Error: Account holder name cannot be empty.\n");
        return;
    }

    /* Read and validate non-negative initial deposit */
    printf("Enter initial deposit amount: ");
    if (scanf("%lf", &initial_deposit) != 1) {
        clear_input_buffer();
        printf("Error: Invalid deposit amount.\n");
        return;
    }
    clear_input_buffer();

    if (initial_deposit < 0.0) {
        printf("Error: Initial deposit cannot be negative.\n");
        return;
    }

    /* Read account type selection and default invalid choices to Chequing */
    printf("Select account type:\n");
    printf("1. Chequing\n");
    printf("2. Savings\n");
    printf("3. Readiline\n");
    printf("Enter your choice: ");
    if (scanf("%d", &type_choice) != 1) {
        clear_input_buffer();
        type_choice = 0;
    } else {
        clear_input_buffer();
    }

    if (type_choice == 1) {
        chosen_type = ACC_CHEQUING;
    } else if (type_choice == 2) {
        chosen_type = ACC_SAVINGS;
    } else if (type_choice == 3) {
        chosen_type = ACC_READILINE;
    } else {
        printf("Invalid account type choice. Defaulting to Chequing.\n");
        chosen_type = ACC_CHEQUING;
    }

    /* Dynamically allocate memory for the new Account struct */
    new_acc = (Account *)malloc(sizeof(Account));
    if (new_acc == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }

    /* Initialize fields safely */
    memset(new_acc, 0, sizeof(Account));
    new_acc->account_id = generate_unique_4digit_id(sys);
    strncpy(new_acc->holder_name, name, MAX_NAME_LEN - 1);
    new_acc->holder_name[MAX_NAME_LEN - 1] = '\0';
    new_acc->acc_type = chosen_type;
    new_acc->balance = 0.0;
    new_acc->tx_count = 0;

    /* Log initial deposit if greater than zero */
    if (initial_deposit > 0.0) {
        if (!record_transaction(new_acc, "Deposit", initial_deposit)) {
            free(new_acc);
            return;
        }
        new_acc->balance = initial_deposit;
    }

    /* Store the new Account pointer in the next available individual slot */
    target_slot = get_account_slot_ptr(sys, sys->count);
    if (target_slot == NULL) {
        printf("Error: Memory allocation failed.\n");
        free(new_acc);
        return;
    }

    *target_slot = new_acc;
    sys->count++;

    printf("Account created successfully for %s with an initial balance of $%.2f.\n",
           new_acc->holder_name, new_acc->balance);
    printf("Account ID: %d\n", new_acc->account_id);
    printf("Account Type: %s\n", account_type_to_string(new_acc->acc_type));
}