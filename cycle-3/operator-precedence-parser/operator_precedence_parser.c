#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char *input;
int i = 0;
char stack[50];
int top = -1;

// Precedence table
// i: input, s: stack
//         i   +   * $
//   i     >   <   <   >
//   +     <   >   <   >
//   * <   >   >   >
//   $     <   <   <   ACCEPT

char prec[4][4] = {
    /*i  +  * $*/
    {'>','<','<','>'}, /* i */
    {'<','>','<','>'}, /* + */
    {'<','>','>','>'}, /* * */
    {'<','<','<','A'}  /* $ */
};

int get_index(char c) {
    switch(c) {
        case 'i': return 0;
        case '+': return 1;
        case '*': return 2;
        case '$': return 3;
    }
    return -1;
}

void push(char c) {
    stack[++top] = c;
}

void pop() {
    top--;
}

char get_top() {
    return stack[top];
}

void check() {
    int j;
    for (j = top; j >= 0; j--) {
        if (stack[j] == 'i') {
            // Found the handle 'i', reduce it to E
            pop();
            push('E');
            printf("\n%s\t%s\tREDUCE E->i", stack, input + i);
            return;
        }
    }
}

int main() {
    input = (char*)malloc(50 * sizeof(char));
    printf("Enter the string: ");
    scanf("%s", input);
    strcat(input, "$");

    push('$');
    printf("\nSTACK\tINPUT\tACTION");
    printf("\n%s\t%s\t", stack, input);

    while (i <= strlen(input)) {
        int idx1 = get_index(get_top());
        int idx2 = get_index(input[i]);

        if (idx1 == -1 || idx2 == -1) {
            printf("\nSyntax Error\n");
            return 1;
        }

        char prec_val = prec[idx1][idx2];

        if (prec_val == '<') {
            push(input[i]);
            i++;
            printf("\n%s\t%s\tSHIFT", stack, input + i);
        } else if (prec_val == '>') {
            check(); // Reduction logic
        } else if (prec_val == 'A') {
            printf("\n\nString is Accepted.\n");
            break;
        } else {
            printf("\nSyntax Error: No relation in table\n");
            return 1;
        }
    }

    free(input);
    return 0;
}
