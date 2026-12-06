/*
 * Usage: ./badge_printer NAME
 * NAME is one argument (use quotes for names with spaces).
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define NAME_CAPACITY 16

/* Upper-cases the first letter of every word and lower-cases the rest. */
static void capitalize_words(char *text)
{
    int start_of_word = 1;

    for (; *text != '\0'; text++) {
        if (isspace((unsigned char)*text)) {
            start_of_word = 1;
        } else if (start_of_word) {
            *text = (char)toupper((unsigned char)*text);
            start_of_word = 0;
        } else {
            *text = (char)tolower((unsigned char)*text);
        }
    }
}

/* Counts the letters a, e, i, o, u (either case). */
static int count_vowels(const char *text)
{
    int count = 0;

    for (; *text != '\0'; text++) {
        if (strchr("aeiouAEIOU", *text) != NULL) {
            count++;
        }
    }
    return count;
}

/* Copies the name into a local buffer, tidies it up and prints the badge. */
static void print_badge(const char *raw_name)
{
    char name[NAME_CAPACITY];

    strcpy(name, raw_name);
    capitalize_words(name);

    printf("+--------------------+\n");
    printf("| %-18s |\n", name);
    printf("| vowels: %-10d |\n", count_vowels(name));
    printf("+--------------------+\n");
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Usage: %s NAME\n", argv[0]);
        return 2;
    }
    print_badge(argv[1]);
    return 0;
}