#include <stdio.h>
#include <string.h>
#include <ctype.h>

char production[10][10];
char first[10][10];
char follow[10][10];
int n;

void addToFirst(char c, char result) {
    int i;
    for (i = 0; first[c - 'A'][i] != '\0'; i++)
        if (first[c - 'A'][i] == result) return;
    first[c - 'A'][i] = result;
}

void findFirst(char c) {
    int i, j;
    if (!(isupper(c))) {
        addToFirst(c, c);
        return;
    }
    for (i = 0; i < n; i++) {
        if (production[i][0] == c) {
            if (production[i][2] == '$') { // Represents epsilon
                addToFirst(c, '$');
            } else {
                for (j = 2; production[i][j] != '\0'; j++) {
                    findFirst(production[i][j]);
                    int k;
                    for (k = 0; first[production[i][j] - 'A'][k] != '\0'; k++) {
                        if (first[production[i][j] - 'A'][k] != '$') {
                           addToFirst(c, first[production[i][j] - 'A'][k]);
                        }
                    }
                    int hasEpsilon = 0;
                    for (k = 0; first[production[i][j] - 'A'][k] != '\0'; k++) {
                        if (first[production[i][j] - 'A'][k] == '$') hasEpsilon = 1;
                    }
                    if (!hasEpsilon) break;
                }
            }
        }
    }
}
// Follow set calculation is more complex and usually requires multiple passes.
// This is a simplified First set calculator. A full implementation would
// require a loop until no more changes occur to the sets.

int main() {
    printf("Enter number of productions: ");
    scanf("%d", &n);
    printf("Enter the productions (e.g., E=T+E, use '$' for epsilon):\n");
    for(int i=0; i<n; i++) {
        scanf("%s", production[i]);
    }

    for(int i=0; i<n; i++) {
        findFirst(production[i][0]);
    }

    printf("\nFirst Sets:\n");
    for(int i=0; i<n; i++) {
        if(i > 0 && production[i][0] == production[i-1][0]) continue;
        printf("FIRST(%c) = { ", production[i][0]);
        for(int j=0; first[production[i][0]-'A'][j] != '\0'; j++) {
            printf("%c ", first[production[i][0]-'A'][j]);
        }
        printf("}\n");
    }

    // Follow set logic would go here.

    return 0;
}
