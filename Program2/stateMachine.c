
/*
 * Usage: ./vending_machine
 * Commands: coin, select, status, cancel, quit
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

#define INPUT_SIZE 128

#define TEA_PRICE 150
#define COFFEE_PRICE 200

typedef enum {
    STATE_IDLE,
    STATE_CREDITED
} MachineState;

/* Parses an integer amount and rejects trailing non-whitespace characters. */
static int parse_coin_amount(const char *text, int *amount)
{
    char *end;
    long value;

    errno = 0;
    value = strtol(text, &end, 10);

    if (text == end || errno == ERANGE ||
        value < INT_MIN || value > INT_MAX) {
        return 0;
    }

    while (isspace((unsigned char)*end)) {
        end++;
    }

    if (*end != '\0') {
        return 0;
    }

    *amount = (int)value;
    return 1;
}

/* Displays the current machine state and available credit. */
static void print_status(MachineState state, int credit)
{
    if (state == STATE_IDLE) {
        puts("State: IDLE; credit: 0");
    } else {
        printf("State: CREDITED; credit: %d\n", credit);
    }
}

/* Processes one command and updates the machine state and credit.
 * Returns 0 when the user requests to quit, otherwise returns 1.
 */
static int process_command(const char *command,
                           MachineState *state, int *credit)
{
    int amount;
    int price;
    const char *product;

    if (strncmp(command, "coin", 4) == 0 &&
        (command[4] == ' ' || command[4] == '\0')) {

        if (command[4] == '\0' ||
            !parse_coin_amount(command + 5, &amount) ||
            (amount != 50 && amount != 100 && amount != 200)) {
            puts("Invalid coin. Use 50, 100 or 200.");
            return 1;
        }

        if (*credit > INT_MAX - amount) {
            puts("Credit limit reached.");
            return 1;
        }

        *credit += amount;
        *state = STATE_CREDITED;

        printf("Accepted %d. Credit: %d.\n", amount, *credit);
    }
    else if (strcmp(command, "select tea") == 0 ||
             strcmp(command, "select coffee") == 0) {

        if (strcmp(command, "select tea") == 0) {
            price = TEA_PRICE;
            product = "tea";
        } else {
            price = COFFEE_PRICE;
            product = "coffee";
        }

        if (*state == STATE_IDLE) {
            puts("Insert coins first.");
        }
        else if (*credit < price) {
            printf("Not enough credit. Price: %d. Credit: %d.\n",
                   price, *credit);
        }
        else {
            printf("Dispensing %s. Change: %d.\n",
                   product, *credit - price);

            *credit = 0;
            *state = STATE_IDLE;
        }
    }
    else if (strcmp(command, "status") == 0) {
        print_status(*state, *credit);
    }
    else if (strcmp(command, "cancel") == 0) {
        if (*state == STATE_IDLE) {
            puts("Nothing to refund.");
        } else {
            printf("Refunded %d.\n", *credit);
            *credit = 0;
            *state = STATE_IDLE;
        }
    }
    else if (strcmp(command, "quit") == 0) {
        puts("Goodbye.");
        return 0;
    }
    else {
        puts("Unknown command.");
    }

    return 1;
}

int main(int argc, char *argv[])
{
    char input[INPUT_SIZE];
    MachineState state = STATE_IDLE;
    int credit = 0;

    if (argc != 1) {
        printf("Usage: %s\n", argv[0]);
        return 2;
    }

    puts("Vending machine ready.");

    while (fgets(input, sizeof(input), stdin) != NULL) {
        if (strchr(input, '\n') == NULL && !feof(stdin)) {
            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* Discard the remainder of an oversized input line. */
            }

            puts("Command too long.");
            continue;
        }

        input[strcspn(input, "\r\n")] = '\0';

        if (!process_command(input, &state, &credit)) {
            break;
        }
    }

    return 0;
}
