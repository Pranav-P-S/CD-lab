%{
#include <stdio.h>
#include <stdlib.h>

void yyerror(const char *s);
int yylex();
%}

%token IDENTIFIER INVALID

%%
input:
    IDENTIFIER    { printf("Valid variable name.\n"); }
  | INVALID       { yyerror("Invalid variable name."); }
;
%%

void yyerror(const char *s) {
    fprintf(stderr, "%s\n", s);
}

int main() {
    printf("Enter a variable name: ");
    yyparse();
    return 0;
}

