/* Checks the syntax of a for loop that has an empty body: "{}" or ";". */
%{
#include <stdio.h>

int yylex(void);
void yyerror(const char *message);
%}

%token FOR ID NUM RELOP ASSIGN PLUSPLUS MINUSMINUS

%%
stmt:
      FOR '(' assign_stmt ';' cond ';' inc_stmt ')' end_stmt
      {
          printf("Valid FOR loop syntax\n");
          YYACCEPT;
      }
    ;

assign_stmt:
      ID ID ASSIGN expr
    | ID ASSIGN expr
    ;

cond:
      ID RELOP expr
    ;

inc_stmt:
      ID ASSIGN expr
    | ID PLUSPLUS
    | ID MINUSMINUS
    ;

end_stmt:
      '{' '}'
    | ';'
    ;

expr:
      ID
    | NUM
    ;
%%

int main(void)
{
    printf("Enter a FOR loop:\n");
    return yyparse();
}

void yyerror(const char *message)
{
    printf("Syntax Error: %s\n", message);
}
