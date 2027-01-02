// Recursive descent parser with one function per non-terminal:
//   E  -> T E'      E' -> + T E' | epsilon
//   T  -> F T'      T' -> * F T' | epsilon
//   F  -> ( E ) | id        where id is a single letter or digit
#include <stdbool.h>
#include "../../common/input.h"

static const char *input; // next symbol to read

static bool parse_e(void);

static bool match(char expected)
{
    if (*input != expected)
        return false;
    input++;
    return true;
}

static bool parse_f(void)
{
    if (match('('))
        return parse_e() && match(')');
    if (!isalnum((unsigned char)*input))
        return false;
    input++;
    return true;
}

static bool parse_t_prime(void)
{
    return !match('*') || (parse_f() && parse_t_prime());
}

static bool parse_t(void)
{
    return parse_f() && parse_t_prime();
}

static bool parse_e_prime(void)
{
    return !match('+') || (parse_t() && parse_e_prime());
}

static bool parse_e(void)
{
    return parse_t() && parse_e_prime();
}

int main(void)
{
    char buffer[100];
    printf("Enter an expression: ");
    read_word(buffer, sizeof buffer);
    input = buffer;

    if (!parse_e() || *input != '\0')
    {
        printf("\nError in parsing string.\n");
        return 1;
    }
    printf("\nString is successfully parsed.\n");
    return 0;
}
