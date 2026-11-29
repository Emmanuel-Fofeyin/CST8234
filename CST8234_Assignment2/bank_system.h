/*******************************************************************************
 * File: bank_system.h
 * Author: Emmanuel Fofeyin
 * Student Number: 041161315
 * Date: 2026-11-29
 * Description: Header file for CST8234 Assignment 2 (Bank Account System).
 *              Defines account types, transaction and account structures,
 *              individual account pointer slots (without arrays or linked lists),
 *              and function prototypes across all modules.
 ******************************************************************************/

#ifndef BANK_SYSTEM_H
#define BANK_SYSTEM_H

#include <time.h>

/* String and history size constants */
#define MAX_NAME_LEN 100
#define MAX_TYPE_LEN 20
#define MAX_TRANSACTIONS 50
#define TIMESTAMP_LEN 20

/* Supported account types */
typedef enum {
    ACC_CHEQUING = 1,
    ACC_SAVINGS = 2,
    ACC_READILINE = 3
} AccountType;

/* Represents a single deposit or withdrawal record */
typedef struct {
    char type[MAX_TYPE_LEN];      /* Transaction label: "Deposit" or "Withdrawal" */
    double amount;
    char timestamp[TIMESTAMP_LEN]; /* Formatted date/time: "YYYY-MM-DD HH:MM:SS" */
    time_t epoch_time;             /* Raw epoch time used for 30-day filtering */
} Transaction;

/* Represents a single bank account and its individual transaction slots */
typedef struct {
    int account_id;
    char holder_name[MAX_NAME_LEN];
    AccountType acc_type;
    double balance;
    Transaction tx_1;
    Transaction tx_2;
    Transaction tx_3;
    Transaction tx_4;
    Transaction tx_5;
    Transaction tx_6;
    Transaction tx_7;
    Transaction tx_8;
    Transaction tx_9;
    Transaction tx_10;
    int tx_count;
} Account;

/* Holds individual Account pointers (no arrays, no linked lists) */
typedef struct {
    Account *acc1;
    Account *acc2;
    Account *acc3;
    Account *acc4;
    Account *acc5;
    Account *acc6;
    Account *acc7;
    Account *acc8;
    Account *acc9;
    Account *acc10;
    int count; /* Number of currently allocated accounts */
} BankSystem;

/* Shared input, formatting, transaction, and account-selection helpers */
void clear_input_buffer(void);
void read_line(char *buffer, size_t size);
const char *account_type_to_string(AccountType type);
void get_current_timestamp(char *buffer, size_t size, time_t *out_epoch);
int record_transaction(Account *acc, const char *tx_type, double amount);
Account **get_account_slot_ptr(BankSystem *sys, int index);
Account *select_account_interactive(BankSystem *sys);

/* Module a: Account creation */
void create_account(BankSystem *sys);

/* Module b: Deposit and withdrawal operations */
void deposit_money(BankSystem *sys);
void withdraw_money(BankSystem *sys);

/* Module c: Displaying account details */
void display_account_details(BankSystem *sys);

/* Module d: Searching accounts */
void search_account_holder(BankSystem *sys);

/* Dynamic memory cleanup helper */
void free_all_accounts(BankSystem *sys);

#endif