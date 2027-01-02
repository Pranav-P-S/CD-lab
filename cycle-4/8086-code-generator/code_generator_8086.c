#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    char op[2], arg1[5], arg2[5], result[5];
    FILE *fin, *fout;

    fin = fopen("input_tac.txt", "r"); // e.g., content: "+ a b t1"
    fout = fopen("output.asm", "w");

    if (!fin || !fout) {
        printf("Error opening files.\n");
        return 1;
    }

    fprintf(fout, "CODE SEGMENT\nASSUME CS:CODE, DS:DATA\nSTART:\n");

    while (fscanf(fin, "%s %s %s %s", op, arg1, arg2, result) != EOF) {
        switch (op[0]) {
            case '+':
                fprintf(fout, "\tMOV AX, %s\n", arg1);
                fprintf(fout, "\tADD AX, %s\n", arg2);
                fprintf(fout, "\tMOV %s, AX\n", result);
                break;
            case '-':
                fprintf(fout, "\tMOV AX, %s\n", arg1);
                fprintf(fout, "\tSUB AX, %s\n", arg2);
                fprintf(fout, "\tMOV %s, AX\n", result);
                break;
            case '*':
                fprintf(fout, "\tMOV AX, %s\n", arg1);
                fprintf(fout, "\tMUL %s\n", arg2);
                fprintf(fout, "\tMOV %s, AX\n", result);
                break;
            case '/':
                fprintf(fout, "\tMOV AX, %s\n", arg1);
                fprintf(fout, "\tDIV %s\n", arg2);
                fprintf(fout, "\tMOV %s, AX\n", result);
                break;
            case '=':
                 fprintf(fout, "\tMOV AX, %s\n", arg1);
                 fprintf(fout, "\tMOV %s, AX\n", result);
                 break;
        }
    }
    
    fprintf(fout, "END START\nCODE ENDS\n");

    fclose(fin);
    fclose(fout);
    printf("Assembly code generated in output.asm\n");

    return 0;
}
