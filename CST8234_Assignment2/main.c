/*******************************************************************************
 * File: main.c
 * Author: Emmanuel Fofeyin
 * Student Number: 041161315
 * Date: 2026-11-29
 * Description: Entry point and main menu loop for the Bank Account System.
 *              Initializes account pointers, dispatches menu actions to each
 *              module, and frees dynamically allocated memory on exit.
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bank_system.h"

/* Initializes all individual Account pointers in BankSystem to NULL */
static void init_bank_system(BankSystem *sys) {
    memset(sys, 0, sizeof(BankSystem));
    sys->acc1 = NULL;
    sys->acc2 = NULL;
    sys->acc3 = NULL;
    sys->acc4 = NULL;
    sys->acc5 = NULL;
    sys->acc6 = NULL;
    sys->acc7 = NULL;
    sys->acc8 = NULL;
    sys->acc9 = NULL;
    sys->acc10 = NULL;
    sys->count = 0;
}

/* Releases all dynamically allocated Account structures */
void free_all_accounts(BankSystem *sys) {
    int i;
    for (i = 0; i < 10; i++) {
        Account **slot = get_account_slot_ptr(sys, i);
        if (slot != NULL && *slot != NULL) {
            free(*slot);
            *slot = NULL;
        }
    }
    sys->count = 0;
}

/* Prints the primary interactive menu options */
static void print_menu(void) {
    printf("Bank Account System Menu:\n");
    printf("1. Create Account\n");
    printf("2. Deposit Money\n");
    printf("3. Withdraw Money\n");
    printf("4. Display Account Details\n");
    printf("5. Search Account Holder\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
}

int main(void) {
    BankSystem sys;
    int choice;

    /* Seed pseudo-random generator used for 4-digit account IDs */
    srand((unsigned int)time(NULL));
    init_bank_system(&sys);

    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid choice. Please try again.\n");
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                create_account(&sys);
                break;
            case 2:
                deposit_money(&sys);
                break;
            case 3:
                withdraw_money(&sys);
                break;
            case 4:
                display_account_details(&sys);
                break;
            case 5:
                search_account_holder(&sys);
                break;
            case 6:
                free_all_accounts(&sys);
                printf("Exiting the system. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
}