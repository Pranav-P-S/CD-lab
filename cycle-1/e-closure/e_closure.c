// Finds the epsilon closure of every state of an NFA. States are numbered from 1.
#include <stdbool.h>
#include "../../common/input.h"

#define MAX_STATES 20
#define MAX_ALPHABET 20
#define EPSILON 'e'

typedef struct
{
    int states[MAX_STATES];
    int count;
} StateList;

static char alphabet[MAX_ALPHABET];
static int alphabet_size;
static int state_count;
static bool epsilon_move[MAX_STATES + 1][MAX_STATES + 1];

static void read_alphabet(void)
{
    printf("Enter the number of alphabets: ");
    alphabet_size = read_int(1, MAX_ALPHABET);
    printf("NOTE:- [Use letter 'e' as epsilon]\n");
    printf("\nEnter alphabets:\n");
    for (int i = 0; i < alphabet_size; i++)
        alphabet[i] = read_char();
}

static bool in_alphabet(char symbol)
{
    for (int i = 0; i < alphabet_size; i++)
        if (alphabet[i] == symbol)
            return true;
    return false;
}

static void read_transitions(void)
{
    printf("Enter number of transitions: ");
    int count = read_int(0, MAX_STATES * MAX_STATES * MAX_ALPHABET);
    printf("NOTE:- [Transition format: state1 alphabet state2]\n");
    printf("NOTE:- [State numbers must be >= 1]\n");
    printf("\nEnter transitions:\n");

    for (int i = 0; i < count; i++)
    {
        int from = read_int(1, state_count);
        char symbol = read_char();
        int to = read_int(1, state_count);
        if (!in_alphabet(symbol))
            input_error("the symbol is not in the alphabet");
        // Only epsilon moves matter for the closure
        if (symbol == EPSILON)
            epsilon_move[from][to] = true;
    }
}

static void find_closure(int state, bool visited[], StateList *closure)
{
    visited[state] = true;
    closure->states[closure->count++] = state;
    for (int next = 1; next <= state_count; next++)
        if (epsilon_move[state][next] && !visited[next])
            find_closure(next, visited, closure);
}

static void print_closure(int state)
{
    bool visited[MAX_STATES + 1] = {false};
    StateList closure = {.count = 0};
    find_closure(state, visited, &closure);

    printf("e-closure(q%d): {", state);
    for (int i = 0; i < closure.count; i++)
        printf("%sq%d", i > 0 ? ", " : "", closure.states[i]);
    printf("}\n");
}

int main(void)
{
    read_alphabet();
    printf("\nEnter the number of states: ");
    state_count = read_int(1, MAX_STATES);
    read_transitions();

    printf("\nE-closures of states:\n");
    printf("----------------------\n");
    for (int state = 1; state <= state_count; state++)
        print_closure(state);
    return 0;
}
