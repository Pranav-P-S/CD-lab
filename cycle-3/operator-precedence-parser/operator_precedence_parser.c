// Operator precedence parser for the grammar E -> E+E | E*E | i.
#include <string.h>
#include "../../common/input.h"

#define MAX_INPUT 50

// Relation between the topmost terminal on the stack (row) and the next input symbol (column):
// '<' shift, '>' reduce, 'A' accept, ' ' error
static const char terminals[] = "i+*$";
static const char precedence[4][4] = {/*        i    +    *    $  */
                                      /* i */ {' ', '>', '>', '>'},
                                      /* + */ {'<', '>', '<', '>'},
                                      /* * */ {'<', '>', '>', '>'},
                                      /* $ */ {'<', '<', '<', 'A'}};

static char stack[MAX_INPUT + 2] = "$"; // kept as a string, so it can be printed
static int top;

static int terminal_index(char symbol)
{
    const char *found = symbol == '\0' ? NULL : strchr(terminals, symbol);
    return found == NULL ? -1 : (int)(found - terminals);
}

static void push(char symbol)
{
    stack[++top] = symbol;
    stack[top + 1] = '\0';
}

static void pop(int count)
{
    top -= count;
    stack[top + 1] = '\0';
}

// The stack never holds two E symbols in a row, so the terminal is at the top or just below it.
static char topmost_terminal(void)
{
    return stack[top] == 'E' ? stack[top - 1] : stack[top];
}

// Replaces the handle on top of the stack with E. Returns the rule, or NULL if nothing matches.
static const char *reduce(void)
{
    static const struct
    {
        const char *handle;
        const char *rule;
    } rules[] = {{"i", "E->i"}, {"E+E", "E->E+E"}, {"E*E", "E->E*E"}};

    for (size_t i = 0; i < sizeof rules / sizeof rules[0]; i++)
    {
        int length = (int)strlen(rules[i].handle);
        if (length <= top && strcmp(stack + top + 1 - length, rules[i].handle) == 0)
        {
            pop(length);
            push('E');
            return rules[i].rule;
        }
    }
    return NULL;
}

// Returns 1 when the input, which ends with '$', is accepted.
static int parse(const char *input)
{
    printf("\nSTACK\tINPUT\tACTION\n%s\t%s\n", stack, input);
    while (1)
    {
        int row = terminal_index(topmost_terminal());
        int column = terminal_index(*input);
        char relation = column < 0 ? ' ' : precedence[row][column];

        if (relation == 'A')
            return strcmp(stack, "$E") == 0;
        if (relation == '<')
        {
            push(*input++);
            printf("%s\t%s\tSHIFT\n", stack, input);
            continue;
        }
        const char *rule = relation == '>' ? reduce() : NULL;
        if (rule == NULL)
            return 0;
        printf("%s\t%s\tREDUCE %s\n", stack, input, rule);
    }
}

int main(void)
{
    char input[MAX_INPUT + 1];
    printf("Enter the string: ");
    read_word(input, MAX_INPUT);
    strcat(input, "$");

    if (!parse(input))
    {
        printf("\nSyntax Error\n");
        return 1;
    }
    printf("\nString is Accepted.\n");
    return 0;
}
