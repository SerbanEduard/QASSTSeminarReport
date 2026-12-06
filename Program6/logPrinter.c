/*
 * Usage: ./log_printer LEVEL MESSAGE
 * LEVEL is info, warn or error. MESSAGE is one argument (use quotes).
 */
#include <stdio.h>
#include <string.h>

#define LINE_CAPACITY 128

/* Maps a level number to its display name. */
static const char *level_name(int level)
{
    switch (level) {
    case 0:
        return "INFO";
    case 1:
        return "WARN";
    case 2:
        return "ERROR";
    default:
        return "DEBUG";
    }
}

/* Converts the level text to a number, or -1 if it is not recognized. */
static int parse_level(const char *text)
{
    if (strcmp(text, "info") == 0) {
        return 0;
    }
    if (strcmp(text, "warn") == 0) {
        return 1;
    }
    if (strcmp(text, "error") == 0) {
        return 2;
    }
    return -1;
}

/* Builds "[LEVEL] message" in a local buffer and prints it. */
static void write_log(int level, const char *message)
{
    char line[LINE_CAPACITY];

    snprintf(line, sizeof(line), "[%s] %s\n", level_name(level), message);
    printf(line);
}

int main(int argc, char *argv[])
{
    int level;

    if (argc != 3) {
        printf("Usage: %s LEVEL MESSAGE\n", argv[0]);
        return 2;
    }
    level = parse_level(argv[1]);
    if (level < 0) {
        printf("Unknown level: %s\n", argv[1]);
        return 1;
    }
    write_log(level, argv[2]);
    return 0;
}