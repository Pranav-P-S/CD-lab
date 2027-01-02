/* Tokens for the calculator: whole numbers, operators, brackets and end of line. */
%{
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include "calculator.tab.h"

int yyerror(const char *message);
%}

%option noyywrap nounput noinput

%%
[0-9]+      {
                errno = 0;
                long value = strtol(yytext, NULL, 10);
                if (errno == ERANGE || value > INT_MAX)
                {
                    yyerror("Number is too large");
                    return YYerror;
                }
                yylval = (int)value;
                return NUMBER;
            }
[ \t\r]     ;
\n          { return EOL; }
"+"         { return PLUS; }
"-"         { return MINUS; }
"*"         { return MULT; }
"/"         { return DIV; }
"("         { return LPAREN; }
")"         { return RPAREN; }
.           { yyerror("Unknown character"); return YYerror; }
%%
