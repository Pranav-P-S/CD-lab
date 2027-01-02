/* Converts an infix expression to its preorder (prefix) and postorder (postfix) forms. */
%code requires {
/* Both forms of one expression */
typedef struct ExpressionForms
{
    char *preorder;
    char *postorder;
} ExpressionForms;

ExpressionForms *new_number(const char *digits);
void yyerror(const char *message);
}

%union {
    ExpressionForms *forms;
}

%token <forms> NUM
%type <forms> expr

%code {
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex(void);
static ExpressionForms *combine(char operator, ExpressionForms *left, ExpressionForms *right);
static void free_forms(ExpressionForms *forms);

static ExpressionForms *result;
}

%destructor { free_forms($$); } <forms>

%left '+' '-'
%left '*' '/'

%%
line:
      expr              { result = $1; }
    ;

expr:
      NUM               { $$ = $1; }
    | expr '+' expr     { $$ = combine('+', $1, $3); }
    | expr '-' expr     { $$ = combine('-', $1, $3); }
    | expr '*' expr     { $$ = combine('*', $1, $3); }
    | expr '/' expr     { $$ = combine('/', $1, $3); }
    | '(' expr ')'      { $$ = $2; }
    ;
%%

static void *checked_malloc(size_t size)
{
    void *memory = malloc(size);
    if (memory == NULL)
    {
        yyerror("out of memory");
        exit(EXIT_FAILURE);
    }
    return memory;
}

static char *copy_text(const char *text)
{
    char *copy = checked_malloc(strlen(text) + 1);
    return strcpy(copy, text);
}

ExpressionForms *new_number(const char *digits)
{
    ExpressionForms *forms = checked_malloc(sizeof *forms);
    forms->preorder = copy_text(digits);
    forms->postorder = copy_text(digits);
    return forms;
}

/* Joins two operands into "op left right" and "left right op", and frees them. */
static ExpressionForms *combine(char operator, ExpressionForms *left, ExpressionForms *right)
{
    ExpressionForms *forms = checked_malloc(sizeof *forms);

    size_t size = strlen(left->preorder) + strlen(right->preorder) + 4;
    forms->preorder = checked_malloc(size);
    snprintf(forms->preorder, size, "%c %s %s", operator, left->preorder, right->preorder);

    size = strlen(left->postorder) + strlen(right->postorder) + 4;
    forms->postorder = checked_malloc(size);
    snprintf(forms->postorder, size, "%s %s %c", left->postorder, right->postorder, operator);

    free_forms(left);
    free_forms(right);
    return forms;
}

static void free_forms(ExpressionForms *forms)
{
    free(forms->preorder);
    free(forms->postorder);
    free(forms);
}

int main(void)
{
    printf("Enter an infix expression and press Enter:\n");
    /* Print only after the whole line has been parsed */
    if (yyparse() != 0)
        return 1;
    printf("Preorder:  %s\n", result->preorder);
    printf("Postorder: %s\n", result->postorder);
    free_forms(result);
    return 0;
}

void yyerror(const char *message)
{
    fflush(stdout);
    fprintf(stderr, "Error: %s\n", message);
}
