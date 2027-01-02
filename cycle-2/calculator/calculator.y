/* Calculator for whole numbers with + - * / and brackets, one expression per line. */
%{
#include <stdio.h>

int yylex(void);
int yyerror(const char *message);
%}

%token NUMBER
%token PLUS MINUS MULT DIV LPAREN RPAREN EOL

%left PLUS MINUS
%left MULT DIV

%%
calclist:
      %empty
    | calclist EOL
    | calclist expr EOL     { printf("= %d\n", $2); }
    | calclist error EOL    { yyerrok; }    /* skip a bad line and carry on */
    ;

expr:
      NUMBER                { $$ = $1; }
    | expr PLUS expr        { $$ = $1 + $3; }
    | expr MINUS expr       { $$ = $1 - $3; }
    | expr MULT expr        { $$ = $1 * $3; }
    | expr DIV expr         {
                                if ($3 == 0)
                                {
                                    yyerror("Division by zero");
                                    YYERROR;
                                }
                                $$ = $1 / $3;
                            }
    | LPAREN expr RPAREN    { $$ = $2; }
    ;
%%

int main(void)
{
    printf("Enter expressions. Press Ctrl+D to exit.\n");
    return yyparse();
}

int yyerror(const char *message)
{
    fflush(stdout);
    fprintf(stderr, "Error: %s\n", message);
    return 0;
}
