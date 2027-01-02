// Converts an NFA with epsilon moves into an equivalent NFA without them.
#include <stdbool.h>
#include "../../common/input.h"

#define MAX_STATES 100
#define MAX_ALPHABET 10
#define EPSILON 'e'

static char alphabet[MAX_ALPHABET];
static int alphabet_size;
static int state_count;
static int start_state;
static bool is_final[MAX_STATES];
static bool move[MAX_STATES][MAX_ALPHABET][MAX_STATES];
static bool closure[MAX_STATES][MAX_STATES];

static int symbol_index(char symbol)
{
    for (int i = 0; i < alphabet_size; i++)
        if (alphabet[i] == symbol)
            return i;
    return -1;
}

static void read_alphabet(void)
{
    printf("Enter the number of alphabets: ");
    alphabet_size = read_int(1, MAX_ALPHABET);
    printf("NOTE: [Use 'e' for epsilon]\n");
    printf("Enter the alphabets:\n");
    for (int i = 0; i < alphabet_size; i++)
        alphabet[i] = read_char();
}

static void read_states(void)
{
    printf("Enter the number of states (e.g., 3 for states 0, 1, 2): ");
    state_count = read_int(1, MAX_STATES);
    printf("Enter the start state: ");
    start_state = read_int(0, state_count - 1);
    printf("Enter the number of final states: ");
    int final_count = read_int(0, state_count);
    printf("Enter the final states:\n");
    for (int i = 0; i < final_count; i++)
        is_final[read_int(0, state_count - 1)] = true;
}

static void read_transitions(void)
{
    printf("Enter number of transitions: ");
    int count = read_int(0, MAX_STATES * MAX_STATES * MAX_ALPHABET);
    printf("NOTE: [Enter transitions in the form: <from_state> <symbol> <to_state>]\n");
    for (int i = 0; i < count; i++)
    {
        int from = read_int(0, state_count - 1);
        int symbol = symbol_index(read_char());
        int to = read_int(0, state_count - 1);
        if (symbol < 0)
            input_error("the symbol is not in the alphabet");
        move[from][symbol][to] = true;
    }
}

static void find_closure(int origin, int state, int epsilon)
{
    closure[origin][state] = true;
    if (epsilon < 0)
        return;
    for (int next = 0; next < state_count; next++)
        if (move[state][epsilon][next] && !closure[origin][next])
            find_closure(origin, next, epsilon);
}

static void print_closures(void)
{
    printf("\n--- Epsilon Closures ---\n");
    for (int i = 0; i < state_count; i++)
    {
        printf("E(%d) = { ", i);
        for (int j = 0; j < state_count; j++)
            if (closure[i][j])
                printf("%d ", j);
        printf("}\n");
    }
}

static void print_set(const bool set[])
{
    bool empty = true;
    printf("{ ");
    for (int i = 0; i < state_count; i++)
    {
        if (!set[i])
            continue;
        printf("%sq%d", empty ? "" : ", ", i);
        empty = false;
    }
    printf("%s }\n", empty ? "(none)" : "");
}

// Adds the closure of every state reachable from `state` on the symbol.
static void add_targets(int state, int symbol, bool targets[])
{
    for (int next = 0; next < state_count; next++)
        if (move[state][symbol][next])
            for (int i = 0; i < state_count; i++)
                targets[i] |= closure[next][i];
}

static void print_transitions(int state)
{
    for (int symbol = 0; symbol < alphabet_size; symbol++)
    {
        if (alphabet[symbol] == EPSILON)
            continue;
        bool targets[MAX_STATES] = {false};
        for (int i = 0; i < state_count; i++)
            if (closure[state][i])
                add_targets(i, symbol, targets);
        printf("q%d -- %c --> ", state, alphabet[symbol]);
        print_set(targets);
    }
}

// A state is final when its closure contains an original final state.
static void print_final_states(void)
{
    bool finals[MAX_STATES] = {false};
    for (int i = 0; i < state_count; i++)
        for (int j = 0; j < state_count; j++)
            finals[i] |= closure[i][j] && is_final[j];
    printf("\nFinal States: ");
    print_set(finals);
}

static void print_nfa(void)
{
    printf("\nEquivalent NFA without Epsilon Transitions:\n");
    printf("===========================================\n");
    printf("Start State: q%d\n", start_state);
    printf("Alphabets: ");
    for (int i = 0; i < alphabet_size; i++)
        if (alphabet[i] != EPSILON)
            printf("%c ", alphabet[i]);
    printf("\nStates: ");
    for (int i = 0; i < state_count; i++)
        printf("q%d ", i);
    printf("\nTransitions:\n");
    for (int i = 0; i < state_count; i++)
        print_transitions(i);
    print_final_states();
}

int main(void)
{
    read_alphabet();
    read_states();
    read_transitions();

    int epsilon = symbol_index(EPSILON);
    for (int i = 0; i < state_count; i++)
        find_closure(i, i, epsilon);

    print_closures();
    print_nfa();
    return 0;
}
