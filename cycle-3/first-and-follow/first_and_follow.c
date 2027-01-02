// Computes the FIRST and FOLLOW sets of a grammar.
// Upper case letters are non-terminals, '#' is epsilon and '$' marks the end of the input.
#include <stdbool.h>
#include <string.h>
#include "../../common/input.h"

#define MAX_PRODUCTIONS 50
#define MAX_LENGTH 50
#define NON_TERMINALS 26
#define SYMBOLS 128
#define EPSILON '#'
#define END_MARK '$'

static char productions[MAX_PRODUCTIONS][MAX_LENGTH];
static int production_count;
static bool first[NON_TERMINALS][SYMBOLS];
static bool follow[NON_TERMINALS][SYMBOLS];

static bool is_non_terminal(char symbol)
{
    return symbol >= 'A' && symbol <= 'Z';
}

// Adds a symbol to a set. Returns true when it was not there before.
static bool add(bool set[], char symbol)
{
    bool added = !set[(int)symbol];
    set[(int)symbol] = true;
    return added;
}

// Adds everything except epsilon. Returns true when the target grew.
static bool add_all(bool target[], const bool source[])
{
    bool changed = false;
    for (int symbol = 0; symbol < SYMBOLS; symbol++)
        if (source[symbol] && symbol != EPSILON)
            changed |= add(target, (char)symbol);
    return changed;
}

// Adds FIRST of a string of symbols to the target.
// Sets *nullable when the whole string can become epsilon.
static bool add_first_of(const char *text, bool target[], bool *nullable)
{
    bool changed = false;
    *nullable = false;
    for (; *text != '\0'; text++)
    {
        if (*text == EPSILON)
            continue;
        if (!is_non_terminal(*text))
            return changed | add(target, *text);
        const bool *set = first[*text - 'A'];
        changed |= add_all(target, set);
        if (!set[EPSILON])
            return changed;
    }
    *nullable = true;
    return changed;
}

// Both sets are built by repeating the rules until nothing changes.
static void find_first_sets(void)
{
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (int i = 0; i < production_count; i++)
        {
            bool nullable;
            bool *target = first[productions[i][0] - 'A'];
            changed |= add_first_of(productions[i] + 2, target, &nullable);
            if (nullable)
                changed |= add(target, EPSILON);
        }
    }
}

// For A -> xBy, FOLLOW(B) gains FIRST(y), and FOLLOW(A) too when y can be empty.
static bool apply_follow_rules(const char *production)
{
    bool changed = false;
    for (const char *symbol = production + 2; *symbol != '\0'; symbol++)
    {
        if (!is_non_terminal(*symbol))
            continue;
        bool nullable;
        bool *target = follow[*symbol - 'A'];
        changed |= add_first_of(symbol + 1, target, &nullable);
        if (nullable)
            changed |= add_all(target, follow[production[0] - 'A']);
    }
    return changed;
}

static void find_follow_sets(void)
{
    add(follow[productions[0][0] - 'A'], END_MARK);
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (int i = 0; i < production_count; i++)
            changed |= apply_follow_rules(productions[i]);
    }
}

static void check_production(const char *production)
{
    if (!is_non_terminal(production[0]) || production[1] != '=' || production[2] == '\0')
        input_error("write a production like E=T+E");
    for (const char *symbol = production; *symbol != '\0'; symbol++)
        if ((unsigned char)*symbol >= SYMBOLS || *symbol == END_MARK)
            input_error("use '#' for epsilon; '$' is reserved for the end of the input");
}

static void read_grammar(void)
{
    printf("Enter number of productions: ");
    production_count = read_int(1, MAX_PRODUCTIONS);
    printf("Enter the productions (e.g., E=T+E, use '#' for epsilon):\n");
    for (int i = 0; i < production_count; i++)
    {
        read_word(productions[i], MAX_LENGTH);
        check_production(productions[i]);
    }
}

static void print_sets(const char *name, bool sets[][SYMBOLS])
{
    bool printed[NON_TERMINALS] = {false};
    printf("\n%s Sets:\n", name);
    for (int i = 0; i < production_count; i++)
    {
        int index = productions[i][0] - 'A';
        if (printed[index])
            continue;
        printed[index] = true;
        printf("%s(%c) = { ", name, productions[i][0]);
        for (int symbol = 0; symbol < SYMBOLS; symbol++)
            if (sets[index][symbol])
                printf("%c ", symbol);
        printf("}\n");
    }
}

int main(void)
{
    read_grammar();
    find_first_sets();
    find_follow_sets();
    print_sets("FIRST", first);
    print_sets("FOLLOW", follow);
    return 0;
}
