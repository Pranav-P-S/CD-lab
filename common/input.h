// Checked input helpers shared by the C programs.
// Each one ends the program with a message when the input is missing or out of range.
#ifndef INPUT_H
#define INPUT_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

static inline void input_error(const char *message)
{
    fflush(stdout);
    fprintf(stderr, "\nInput error: %s\n", message);
    exit(EXIT_FAILURE);
}

// Reads a whole number from min to max.
static inline int read_int(int min, int max)
{
    int value;
    if (scanf("%d", &value) != 1 || value < min || value > max)
    {
        char message[80];
        snprintf(message, sizeof message, "expected a number from %d to %d", min, max);
        input_error(message);
    }
    return value;
}

// Reads the next character that is not white space.
static inline char read_char(void)
{
    char value;
    if (scanf(" %c", &value) != 1)
        input_error("expected a character");
    return value;
}

// Reads one word into a buffer of the given size.
static inline void read_word(char *buffer, int size)
{
    char format[16];
    snprintf(format, sizeof format, "%%%ds", size - 1);
    if (scanf(format, buffer) != 1)
        input_error("expected a word");

    int next = getchar();
    if (next != EOF && !isspace(next))
        input_error("the word is too long");
    ungetc(next, stdin);
}

static inline FILE *open_file(const char *name, const char *mode)
{
    FILE *file = fopen(name, mode);
    if (file == NULL)
    {
        fflush(stdout);
        perror(name);
        exit(EXIT_FAILURE);
    }
    return file;
}

#endif
