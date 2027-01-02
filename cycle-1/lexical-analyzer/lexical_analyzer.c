// Splits a source file into keywords, identifiers, numbers, operators and symbols.
#include <stdbool.h>
#include <string.h>
#include "../../common/input.h"

#define MAX_TOKEN 100

static const char *const keywords[] = {"int",   "float", "char",   "if",  "else",
                                       "while", "for",   "return", "void"};

static bool is_keyword(const char *word)
{
    for (size_t i = 0; i < sizeof keywords / sizeof keywords[0]; i++)
        if (strcmp(word, keywords[i]) == 0)
            return true;
    return false;
}

static bool is_word_char(int ch)
{
    return isalnum(ch) || ch == '_';
}

static bool is_digit_char(int ch)
{
    return isdigit(ch);
}

// Reads the rest of a token that starts with `ch`. Longer tokens are cut to fit.
static void read_token(FILE *file, int ch, bool (*belongs)(int), char token[MAX_TOKEN])
{
    int length = 0;
    while (ch != EOF && belongs(ch))
    {
        if (length < MAX_TOKEN - 1)
            token[length++] = (char)ch;
        ch = fgetc(file);
    }
    token[length] = '\0';
    ungetc(ch, file);
}

static void analyze(FILE *file)
{
    char token[MAX_TOKEN];
    int ch; // int, so that EOF differs from every character
    while ((ch = fgetc(file)) != EOF)
    {
        if (isspace(ch))
            continue;
        if (isalpha(ch) || ch == '_')
        {
            read_token(file, ch, is_word_char, token);
            printf("%s: %s\n", is_keyword(token) ? "Keyword" : "Identifier", token);
        }
        else if (isdigit(ch))
        {
            read_token(file, ch, is_digit_char, token);
            printf("Number: %s\n", token);
        }
        else if (ch != '\0' && strchr("+-*/=", ch))
            printf("Operator: %c\n", ch);
        else if (ch != '\0' && strchr(";,(){}", ch))
            printf("Symbol: %c\n", ch);
        else
            printf("Unknown character: %c\n", ch);
    }
}

int main(void)
{
    char filename[256];
    printf("Enter file name: ");
    read_word(filename, sizeof filename);

    FILE *file = open_file(filename, "r");
    printf("Lexical Analysis Output:\n\n");
    analyze(file);
    fclose(file);
    return 0;
}
