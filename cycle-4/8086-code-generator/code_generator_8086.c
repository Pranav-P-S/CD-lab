// Generates 8086 assembly (MASM syntax) from three-address code.
// Each line of input_tac.txt is "operator operand1 operand2 result", for example "+ a b t1".
// For an assignment the second operand is not used: "= t1 - x".
#include <stdbool.h>
#include <string.h>
#include "../../common/input.h"

#define MAX_LINES 100
#define MAX_NAME 32
#define MAX_VARIABLES (MAX_LINES * 3)

typedef struct
{
    char operator[2];
    char left[MAX_NAME];
    char right[MAX_NAME];
    char result[MAX_NAME];
} Instruction;

static Instruction code[MAX_LINES];
static int line_count;
static const char *variables[MAX_VARIABLES];
static int variable_count;

static bool is_variable(const char *operand)
{
    return isalpha((unsigned char)operand[0]) || operand[0] == '_';
}

// Variables get a prefix, because names such as "c" and "ax" are reserved words in MASM.
static const char *prefix(const char *operand)
{
    return is_variable(operand) ? "v_" : "";
}

// Remembers a name so that it gets storage. Numbers need none.
static void add_variable(const char *name)
{
    if (!is_variable(name))
        return;
    for (int i = 0; i < variable_count; i++)
        if (strcmp(variables[i], name) == 0)
            return;
    variables[variable_count++] = name;
}

static void read_code(const char *filename)
{
    FILE *file = open_file(filename, "r");
    Instruction next;
    int fields;
    while ((fields = fscanf(file, "%1s %31s %31s %31s", next.operator, next.left, next.right, next.result)) ==
           4)
    {
        if (strchr("+-*/=", next.operator[0]) == NULL)
            input_error("the operator must be one of + - * / =");
        if (line_count == MAX_LINES)
            input_error("too many lines of three-address code");
        code[line_count++] = next;
    }
    if (fields != EOF)
        input_error("each line needs an operator, two operands and a result");
    fclose(file);
}

static void collect_variables(void)
{
    for (int i = 0; i < line_count; i++)
    {
        add_variable(code[i].left);
        if (code[i].operator[0] != '=')
            add_variable(code[i].right);
        add_variable(code[i].result);
    }
}

static void write_instruction(FILE *out, const Instruction *line)
{
    const char *right = line->right;
    fprintf(out, "\tMOV AX, %s%s\n", prefix(line->left), line->left);
    switch (line->operator[0])
    {
    case '+':
        fprintf(out, "\tADD AX, %s%s\n", prefix(right), right);
        break;
    case '-':
        fprintf(out, "\tSUB AX, %s%s\n", prefix(right), right);
        break;
    case '*': // MUL and DIV cannot take a constant, so the operand goes through BX
        fprintf(out, "\tMOV BX, %s%s\n\tMUL BX\n", prefix(right), right);
        break;
    case '/': // DIV divides DX:AX, so DX has to be cleared first
        fprintf(out, "\tMOV BX, %s%s\n\tMOV DX, 0\n\tDIV BX\n", prefix(right), right);
        break;
    }
    fprintf(out, "\tMOV %s%s, AX\n", prefix(line->result), line->result);
}

static void write_program(const char *filename)
{
    FILE *out = open_file(filename, "w");
    fprintf(out, "STACK SEGMENT STACK\n\tDW 64 DUP(?)\nSTACK ENDS\n\n");
    fprintf(out, "DATA SEGMENT\n");
    for (int i = 0; i < variable_count; i++)
        fprintf(out, "\tv_%s DW ?\n", variables[i]);
    fprintf(out, "DATA ENDS\n\n");

    fprintf(out, "CODE SEGMENT\nASSUME CS:CODE, DS:DATA\nSTART:\n");
    fprintf(out, "\tMOV AX, DATA\n\tMOV DS, AX\n");
    for (int i = 0; i < line_count; i++)
        write_instruction(out, &code[i]);
    fprintf(out, "\tMOV AH, 4CH\n\tINT 21H\n"); // return to DOS
    fprintf(out, "CODE ENDS\nEND START\n");
    fclose(out);
}

int main(void)
{
    read_code("input_tac.txt");
    collect_variables();
    write_program("output.asm");
    printf("Assembly code generated in output.asm\n");
    return 0;
}
