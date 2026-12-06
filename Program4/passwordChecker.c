
/*
 * password_check.c
 * Test program 4 for the "AI in Reverse Engineering" seminar experiment.
 * A simple password authentication program with a weak comparison.
 * Written only for educational analysis.
 *
 * Usage: ./password_check PASSWORD
 * The expected password is supplied through the APP_PASSWORD environment variable.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COMPARE_LENGTH 6

/* Checks whether both passwords contain at least the required
 * number of characters.
 */
static int has_minimum_length(const char *password)
{
    return strlen(password) >= COMPARE_LENGTH;
}

/* Compares only the first COMPARE_LENGTH characters.
 * Characters after that position are ignored.
 */
static int weak_password_match(const char *input, const char *stored)
{
    if (!has_minimum_length(input) || !has_minimum_length(stored)) {
        return 0;
    }

    return strncmp(input, stored, COMPARE_LENGTH) == 0;
}

int main(int argc, char *argv[])
{
    const char *stored_password;

    if (argc != 2) {
        printf("Usage: %s PASSWORD\n", argv[0]);
        return 2;
    }

    stored_password = getenv("APP_PASSWORD");

    if (stored_password == NULL ||
        !has_minimum_length(stored_password)) {
        puts("Password configuration error.");
        return 3;
    }

    if (weak_password_match(argv[1], stored_password)) {
        puts("Access granted.");
        return 0;
    }

    puts("Access denied.");
    return 1;
}
