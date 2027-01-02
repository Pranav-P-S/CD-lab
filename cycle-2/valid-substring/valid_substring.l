name .*[pP][rR][aA][nN].*
%%
{name} printf("Invalid\n");
exit exit(0);
.* printf("Valid\n");
%%
int main()
{
    yylex();
}

int yywrap() {
    return 1;
}
