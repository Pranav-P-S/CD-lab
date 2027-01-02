/* Tokens for the infix converter: whole numbers, operators and brackets. */
%{
#include "bnf_to_yacc.tab.h"
%}

%option noyywrap nounput noinput

%%
[0-9]+      { yylval.forms = new_number(yytext); return NUM; }
[-+*/()]    { return yytext[0]; }
[ \t\r]     ;
\n          { return 0; }
.           { yyerror("Invalid character"); return YYerror; }
%%
