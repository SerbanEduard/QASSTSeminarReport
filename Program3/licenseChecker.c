/*
 * Usage: ./license_check KEY
 * Key format: XXXX-XXXX-DDDD (letters or digits, then 4 digits)
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define KEY_LENGTH 14

static const char MASTER_KEY[] = "TEST-ABCD-2026";

/* Checks the shape of the key: 14 characters, dashes at positions 4 and 9,
 * every other character a letter or digit. */
static int has_valid_format(const char *key)
{
    size_t i;

    if (strlen(key) != KEY_LENGTH) {
        return 0;
    }
    for (i = 0; i < KEY_LENGTH; i++) {
        if (i == 4 || i == 9) {
            if (key[i] != '-') {
                return 0;
            }
        } else if (!isalnum((unsigned char)key[i])) {
            return 0;
        }
    }
    return 1;
}

/* Simple rolling hash over the first n characters, reduced to 4 digits. */
static unsigned int compute_checksum(const char *text, size_t n)
{
    unsigned int sum = 7;
    size_t i;

    for (i = 0; i < n; i++) {
        sum = sum * 31u + (unsigned char)text[i];
    }
    return sum % 10000u;
}

/* A key is valid if it is the master key, or if the last group equals
 * the checksum of the first two groups (characters 0 to 8). */
static int is_valid_key(const char *key)
{
    char expected[5];

    if (strcmp(key, MASTER_KEY) == 0) {
        return 1;
    }
    if (!has_valid_format(key)) {
        return 0;
    }
    snprintf(expected, sizeof(expected), "%04u", compute_checksum(key, 9));
    return strcmp(key + 10, expected) == 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Usage: %s KEY\n", argv[0]);
        return 2;
    }
    if (is_valid_key(argv[1])) {
        puts("License accepted.");
        return 0;
    }
    puts("Invalid license key.");
    return 1;
}