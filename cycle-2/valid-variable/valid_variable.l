/* Tokens for the variable checker: a letter followed by letters or digits is a name. */
%{
#include "valid_variable.tab.h"
%}

%option noyywrap nounput noinput

%%
[a-zA-Z][a-zA-Z0-9]*    { return IDENTIFIER; }
\r                      ;
\n                      { return 0; }   /* end of input */
.                       { return (unsigned char)yytext[0]; }
%%
