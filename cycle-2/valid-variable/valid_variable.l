%{
#include "y.tab.h"
%}

%%
[a-zA-Z][a-zA-Z0-9]*   { return IDENTIFIER; }
.                      { return INVALID; }
\n                     { return 0; }  // End of input on newline
%%

int yywrap() {
    return 1;
}

