
/*
 * Usage: ./text_analyzer TEXT
 * Counts ASCII letters, ignoring case and non-letter characters.
 */

#include <stdio.h>
#include <string.h>
#include <stddef.h>

#define ALPHABET_SIZE 26

/* Counts the occurrences of each letter in the input text.
 * Uppercase letters are treated as lowercase.
 * Non-letter characters are ignored.
 */
static size_t count_letters(const char *text, size_t frequencies[ALPHABET_SIZE])
{
    size_t total = 0;
    size_t i;

    for (i = 0; text[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)text[i];

        if (ch >= 'A' && ch <= 'Z') {
            ch = (unsigned char)(ch - 'A' + 'a');
        }

        if (ch >= 'a' && ch <= 'z') {
            frequencies[ch - 'a']++;
            total++;
        }
    }

    return total;
}

/* Finds the index of the most frequent letter.
 * If multiple letters have the same frequency, the alphabetically
 * first one is returned. Returns -1 if no letters were counted.
 */
static int find_most_frequent(const size_t frequencies[ALPHABET_SIZE])
{
    size_t max_count = 0;
    int max_index = -1;
    size_t i;

    for (i = 0; i < ALPHABET_SIZE; i++) {
        if (frequencies[i] > max_count) {
            max_count = frequencies[i];
            max_index = (int)i;
        }
    }

    return max_index;
}

int main(int argc, char *argv[])
{
    size_t frequencies[ALPHABET_SIZE] = {0};
    size_t total;
    int most_frequent;

    if (argc != 2) {
        printf("Usage: %s TEXT\n", argv[0]);
        return 2;
    }

    total = count_letters(argv[1], frequencies);

    if (total == 0) {
        puts("No letters found.");
        return 0;
    }

    most_frequent = find_most_frequent(frequencies);

    printf("Total letters: %zu\n", total);
    printf("Most frequent letter: %c (%zu occurrences)\n",
           'a' + most_frequent, frequencies[most_frequent]);

    return 0;
}
