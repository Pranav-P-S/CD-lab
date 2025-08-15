#include <stdio.h>
#include <string.h>
#include <ctype.h>

char *input;
int i = 0;
int error = 0;

void E();
void E_prime();
void T();
void T_prime();
void F();

void match(char expected) {
    if (input[i] == expected) {
        i++;
    } else {
        error = 1;
    }
}

void F() {
    if (input[i] == '(') {
        match('(');
        E();
        match(')');
    } else if (isalnum(input[i])) {
        i++; // Assuming 'id' is any alphanumeric char
    } else {
        error = 1;
    }
}

void T_prime() {
    if (input[i] == '*') {
        match('*');
        F();
        T_prime();
    }
}

void T() {
    F();
    T_prime();
}

void E_prime() {
    if (input[i] == '+') {
        match('+');
        T();
        E_prime();
    }
}

void E() {
    T();
    E_prime();
}

int main() {
    char buffer[50];
    printf("Enter an expression: ");
    scanf("%s", buffer);
    input = buffer;
    E();

    if (strlen(input) == i && error == 0) {
        printf("\nString is successfully parsed.\n");
    } else {
        printf("\nError in parsing string.\n");
    }
    return 0;
}
