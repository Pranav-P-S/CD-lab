
/* calc.l: Lexer with the shared struct definition */
%{
#include "y.tab.h"
#include <stdlib.h>
#include <string.h>

/*
 * ADD THIS DEFINITION HERE
 * This makes the struct's layout known to the lexer.
*/
typedef struct ExpressionForms {
    char *preorder;
    char *postorder;
} ExpressionForms;

void yyerror(char *);
%}

%%
[0-9]+      {
                /* This code will now work because the struct is defined */
                yylval.forms = (struct ExpressionForms*) malloc(sizeof(struct ExpressionForms));
                if (!yylval.forms) { yyerror("malloc failed"); exit(1); }
                
                yylval.forms->preorder = strdup(yytext);
                yylval.forms->postorder = strdup(yytext);

                return NUM;
            }
[-+*/()]    { return yytext[0]; }
[ \t]       ;
\n          { return 0; }
.           { yyerror("Invalid character"); }

%%

int yywrap(void) {
    return 1;
}

