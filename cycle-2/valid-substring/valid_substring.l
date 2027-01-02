/* Rejects every line that contains "pran" in upper, lower or mixed case. */
%{
#include <stdio.h>
#include <stdlib.h>
%}

%option noyywrap nounput noinput

name    .*[pP][rR][aA][nN].*

%%
{name}  printf("Invalid\n");
exit    exit(0);
.+      printf("Valid\n");
\n      ;
%%

int main(void)
{
    printf("Enter lines to check, or exit to stop:\n");
    return yylex();
}
