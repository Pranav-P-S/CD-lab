/* Accepts a line that holds exactly one variable name. */
%{
#include <stdio.h>

int yylex(void);
void yyerror(const char *message);
%}

%token IDENTIFIER

%%
input:
      IDENTIFIER
    ;
%%

int main(void)
{
    printf("Enter a variable name: ");
    /* Report success only after the whole line has been parsed */
    if (yyparse() != 0)
    {
        printf("Invalid variable name.\n");
        return 1;
    }
    printf("Valid variable name.\n");
    return 0;
}

void yyerror(const char *message)
{
    (void)message;  /* main prints the result */
}
