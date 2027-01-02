/* Tokens for the header of a C for loop. */
%{
#include "for_loop_syntax.tab.h"
%}

%option noyywrap nounput noinput

%%
"for"                           { return FOR; }
"++"                            { return PLUSPLUS; }
"--"                            { return MINUSMINUS; }
"="|"+="|"-="|"*="|"/="|"%="    { return ASSIGN; }
"=="|"!="|"<"|">"|"<="|">="     { return RELOP; }
[0-9]+                          { return NUM; }
[a-zA-Z_][a-zA-Z0-9_]*          { return ID; }
[ \t\r\n]+                      ;
.                               { return (unsigned char)yytext[0]; }
%%
