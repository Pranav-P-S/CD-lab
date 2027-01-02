// Minimizes a complete DFA with the Myhill-Nerode table-filling method.
#include <stdbool.h>
#include <string.h>
#include "../../common/input.h"

#define MAX 20

static int state_count;
static int alphabet_size;
static char states[MAX + 1];
static char alphabet[MAX + 1];
static bool is_final[MAX];
static int transition[MAX][MAX];

// distinct[i][j] with j < i is 1 when states i and j cannot be merged
static int distinct[MAX][MAX];

// Returns the position of `symbol` in `text`, or ends the program if it is missing.
static int index_in(const char *text, char symbol)
{
    const char *found = strchr(text, symbol);
    if (found == NULL)
        input_error("unknown state or symbol");
    return (int)(found - text);
}

static void read_names(char *names, int count)
{
    read_word(names, MAX + 1);
    if ((int)strlen(names) != count)
        input_error("the number of names does not match");
}

static void read_final_states(void)
{
    printf("Enter number of final states: ");
    int count = read_int(0, state_count);
    printf("Enter final state names (e.g., B C): ");
    for (int i = 0; i < count; i++)
        is_final[index_in(states, read_char())] = true;
}

static void read_transitions(void)
{
    for (int i = 0; i < state_count; i++)
        for (int j = 0; j < alphabet_size; j++)
            transition[i][j] = -1;

    printf("Enter number of transitions: ");
    int count = read_int(0, MAX * MAX);
    printf("Enter transitions (format: A a B):\n");
    for (int i = 0; i < count; i++)
    {
        int from = index_in(states, read_char());
        int symbol = index_in(alphabet, read_char());
        transition[from][symbol] = index_in(states, read_char());
    }

    for (int i = 0; i < state_count; i++)
        for (int j = 0; j < alphabet_size; j++)
            if (transition[i][j] < 0)
                input_error("every state needs a transition for every symbol");
}

static void read_dfa(void)
{
    printf("Enter number of states: ");
    state_count = read_int(1, MAX);
    printf("Enter state names (e.g., ABC): ");
    read_names(states, state_count);
    printf("Enter size of alphabet: ");
    alphabet_size = read_int(1, MAX);
    printf("Enter alphabet characters (e.g., ab): ");
    read_names(alphabet, alphabet_size);
    read_final_states();
    read_transitions();
}

static void print_table(void)
{
    for (int i = 0; i < state_count; i++)
    {
        for (int j = 0; j < state_count; j++)
            printf("%d ", distinct[i][j]);
        printf("\n");
    }
}

static void mark_final_pairs(void)
{
    for (int i = 0; i < state_count; i++)
        for (int j = 0; j < i; j++)
            distinct[i][j] = is_final[i] != is_final[j];
}

// Two states differ when some symbol leads them to states that differ.
static bool leads_to_distinct(int i, int j)
{
    for (int k = 0; k < alphabet_size; k++)
    {
        int a = transition[i][k];
        int b = transition[j][k];
        if (distinct[a][b] || distinct[b][a])
            return true;
    }
    return false;
}

static void fill_table(void)
{
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (int i = 0; i < state_count; i++)
            for (int j = 0; j < i; j++)
                if (!distinct[i][j] && leads_to_distinct(i, j))
                {
                    distinct[i][j] = 1;
                    changed = true;
                }
    }
}

// Each group of equivalent states is represented by its first state.
static int group_of(int state)
{
    for (int i = 0; i < state; i++)
        if (!distinct[state][i])
            return i;
    return state;
}

static void print_group(int group)
{
    printf("{");
    for (int i = group; i < state_count; i++)
        if (group_of(i) == group)
            printf("%s%c", i > group ? "," : "", states[i]);
    printf("}");
}

static void print_minimized_dfa(void)
{
    printf("\nMinimized DFA Transitions:\n");
    for (int i = 0; i < state_count; i++)
    {
        if (group_of(i) != i)
            continue;
        print_group(i);
        for (int k = 0; k < alphabet_size; k++)
        {
            printf(" -%c-> ", alphabet[k]);
            print_group(group_of(transition[i][k]));
            printf("\n");
        }
    }
}

int main(void)
{
    read_dfa();

    mark_final_pairs();
    printf("\nAfter marking initial distinguishable pairs:\n");
    print_table();

    fill_table();
    printf("\nFinal Myhill-Nerode Table:\n");
    print_table();

    print_minimized_dfa();
    return 0;
}
