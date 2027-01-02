
/* calc.y: YACC parser for BOTH preorder and postfix conversion */
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* This struct will hold both expression forms */
typedef struct ExpressionForms {
    char *preorder;
    char *postorder;
} ExpressionForms;

void yyerror(char *s);
int yylex(void);
%}

/* Update the union to hold a pointer to our new struct */
%union {
    struct ExpressionForms *forms;
}

/* Update tokens and types to use the 'forms' struct pointer */
%token <forms> NUM
%type <forms> expr

/* Operator precedence is unchanged */
%left '+' '-'
%left '*' '/'

%%

line: expr {
              printf("Preorder:  %s\n", $1->preorder);
              printf("Postorder: %s\n", $1->postorder);
              
              /* Free all the final allocated memory */
              free($1->preorder);
              free($1->postorder);
              free($1);
              
              YYACCEPT;
            }
    ;

expr: NUM
        {
            $$ = $1; /* The lexer now provides the complete struct for a number */
        }
    | expr '+' expr
        {
            /* 1. Allocate a new struct for the result */
            $$ = (ExpressionForms*) malloc(sizeof(ExpressionForms));
            if (!$$) { yyerror("malloc failed"); exit(1); }

            /* 2. Build the preorder string: op A B */
            int pre_len = strlen($1->preorder) + strlen($3->preorder) + 4;
            $$->preorder = (char*) malloc(pre_len);
            sprintf($$->preorder, "+ %s %s", $1->preorder, $3->preorder);

            /* 3. Build the postorder string: A B op */
            int post_len = strlen($1->postorder) + strlen($3->postorder) + 4;
            $$->postorder = (char*) malloc(post_len);
            sprintf($$->postorder, "%s %s +", $1->postorder, $3->postorder);
            
            /* 4. Free the memory used by the child expressions */
            free($1->preorder); free($1->postorder); free($1);
            free($3->preorder); free($3->postorder); free($3);
        }
    | expr '-' expr
        {
            $$ = (ExpressionForms*) malloc(sizeof(ExpressionForms));
            if (!$$) { yyerror("malloc failed"); exit(1); }

            int pre_len = strlen($1->preorder) + strlen($3->preorder) + 4;
            $$->preorder = (char*) malloc(pre_len);
            sprintf($$->preorder, "- %s %s", $1->preorder, $3->preorder);

            int post_len = strlen($1->postorder) + strlen($3->postorder) + 4;
            $$->postorder = (char*) malloc(post_len);
            sprintf($$->postorder, "%s %s -", $1->postorder, $3->postorder);
            
            free($1->preorder); free($1->postorder); free($1);
            free($3->preorder); free($3->postorder); free($3);
        }
    | expr '*' expr
        {
            $$ = (ExpressionForms*) malloc(sizeof(ExpressionForms));
            if (!$$) { yyerror("malloc failed"); exit(1); }

            int pre_len = strlen($1->preorder) + strlen($3->preorder) + 4;
            $$->preorder = (char*) malloc(pre_len);
            sprintf($$->preorder, "* %s %s", $1->preorder, $3->preorder);

            int post_len = strlen($1->postorder) + strlen($3->postorder) + 4;
            $$->postorder = (char*) malloc(post_len);
            sprintf($$->postorder, "%s %s *", $1->postorder, $3->postorder);
            
            free($1->preorder); free($1->postorder); free($1);
            free($3->preorder); free($3->postorder); free($3);
        }
    | expr '/' expr
        {
            $$ = (ExpressionForms*) malloc(sizeof(ExpressionForms));
            if (!$$) { yyerror("malloc failed"); exit(1); }

            int pre_len = strlen($1->preorder) + strlen($3->preorder) + 4;
            $$->preorder = (char*) malloc(pre_len);
            sprintf($$->preorder, "/ %s %s", $1->preorder, $3->preorder);

            int post_len = strlen($1->postorder) + strlen($3->postorder) + 4;
            $$->postorder = (char*) malloc(post_len);
            sprintf($$->postorder, "%s %s /", $1->postorder, $3->postorder);
            
            free($1->preorder); free($1->postorder); free($1);
            free($3->preorder); free($3->postorder); free($3);
        }
    | '(' expr ')'
        {
            $$ = $2; /* Parentheses don't change anything, just pass the struct up */
        }
    ;

%%

int main(void) {
    printf("Enter an infix expression and press Enter:\n");
    yyparse();
    return 0;
}

void yyerror(char *s) {
    fprintf(stderr, "Error: %s\n", s);
}
