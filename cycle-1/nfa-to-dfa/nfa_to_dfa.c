// Converts an NFA, with or without epsilon moves, into a DFA by subset construction.
#include <stdbool.h>
#include "../../common/input.h"

#define MAX_STATES 20
#define MAX_ALPHABET 20
#define MAX_DFA_STATES 1024
#define EPSILON 'e'

// A set of NFA states, one bit per state
typedef unsigned int StateSet;

static char alphabet[MAX_ALPHABET];
static int alphabet_size;
static int state_count;
static int start_state;
static StateSet final_states;
static StateSet move[MAX_STATES][MAX_ALPHABET];
static StateSet epsilon_move[MAX_STATES];
static StateSet closure[MAX_STATES];

static StateSet dfa_states[MAX_DFA_STATES];
static int dfa_state_count;
static int dfa[MAX_DFA_STATES][MAX_ALPHABET]; // -1 means no transition

static bool contains(StateSet set, int state)
{
    return set >> state & 1u;
}

// Stores the input symbols. Epsilon is not one of them, so it gets no DFA column.
static void read_alphabet(void)
{
    printf("Enter number of alphabets: ");
    int count = read_int(1, MAX_ALPHABET);
    printf("Enter the alphabets (e for epsilon):\n");
    for (int i = 0; i < count; i++)
    {
        char symbol = read_char();
        if (symbol != EPSILON)
            alphabet[alphabet_size++] = symbol;
    }
}

static void add_transition(int from, char symbol, int to)
{
    if (symbol == EPSILON)
    {
        epsilon_move[from] |= 1u << to;
        return;
    }
    for (int i = 0; i < alphabet_size; i++)
        if (alphabet[i] == symbol)
        {
            move[from][i] |= 1u << to;
            return;
        }
    input_error("the symbol is not in the alphabet");
}

static void read_nfa(void)
{
    read_alphabet();
    printf("Enter number of states: ");
    state_count = read_int(1, MAX_STATES);
    printf("Enter number of transitions: ");
    int transitions = read_int(0, MAX_STATES * MAX_STATES * MAX_ALPHABET);
    printf("Enter transitions (from symbol to):\n");
    for (int i = 0; i < transitions; i++)
    {
        int from = read_int(0, state_count - 1);
        char symbol = read_char();
        add_transition(from, symbol, read_int(0, state_count - 1));
    }

    printf("Enter the start state: ");
    start_state = read_int(0, state_count - 1);
    printf("Enter number of final states: ");
    int finals = read_int(0, state_count);
    printf("Enter final states: ");
    for (int i = 0; i < finals; i++)
        final_states |= 1u << read_int(0, state_count - 1);
}

static void find_closure(int origin, int state)
{
    closure[origin] |= 1u << state;
    for (int next = 0; next < state_count; next++)
        if (contains(epsilon_move[state], next) && !contains(closure[origin], next))
            find_closure(origin, next);
}

static StateSet targets(StateSet from, int symbol)
{
    StateSet result = 0;
    for (int state = 0; state < state_count; state++)
    {
        if (!contains(from, state))
            continue;
        for (int next = 0; next < state_count; next++)
            if (contains(move[state][symbol], next))
                result |= closure[next];
    }
    return result;
}

// Returns the number of a DFA state, adding it when it is new.
static int dfa_state_index(StateSet set)
{
    for (int i = 0; i < dfa_state_count; i++)
        if (dfa_states[i] == set)
            return i;
    if (dfa_state_count == MAX_DFA_STATES)
        input_error("the DFA has too many states");
    dfa_states[dfa_state_count] = set;
    return dfa_state_count++;
}

static void subset_construction(void)
{
    for (int state = 0; state < state_count; state++)
        find_closure(state, state);

    dfa_state_index(closure[start_state]);
    // The loop also reaches the states that it adds
    for (int i = 0; i < dfa_state_count; i++)
        for (int symbol = 0; symbol < alphabet_size; symbol++)
        {
            StateSet next = targets(dfa_states[i], symbol);
            dfa[i][symbol] = next == 0 ? -1 : dfa_state_index(next);
        }
}

static void print_set(StateSet set)
{
    bool first = true;
    printf("{");
    for (int state = 0; state < state_count; state++)
    {
        if (!contains(set, state))
            continue;
        printf("%sq%d", first ? "" : " ", state);
        first = false;
    }
    printf("}\t");
}

static void print_dfa(void)
{
    printf("\nDFA Transition Table:\n");
    printf("---------------------\n\t");
    for (int i = 0; i < alphabet_size; i++)
        printf("%c\t", alphabet[i]);
    printf("\n");

    for (int i = 0; i < dfa_state_count; i++)
    {
        printf("%c", dfa_states[i] & final_states ? '*' : ' ');
        print_set(dfa_states[i]);
        for (int symbol = 0; symbol < alphabet_size; symbol++)
        {
            if (dfa[i][symbol] < 0)
                printf("-\t");
            else
                print_set(dfa_states[dfa[i][symbol]]);
        }
        printf("\n");
    }
}

int main(void)
{
    read_nfa();
    subset_construction();
    print_dfa();
    return 0;
}
