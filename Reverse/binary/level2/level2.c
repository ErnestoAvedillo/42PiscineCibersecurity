#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int no(){
    puts("Nope.");
    exit(1);
}
int ok(){
    puts("Good job.");
}


int main() {
    char nextchar[4];      // epb-39
    char input[24];  // epb-35
    char mystr[9];   // epb-1d
    int i;           // epb-14
    int j;           // epb-10
    int val;         // epb-0c
    int l=0;           // epb-08

    printf("Please enter key: ");
    val = scanf("%23s", input);
    if (val != 1) {
        no();
    }
    if (input[1]!='0') {
        no();
    }
    if (input[0]!='0') {
        no();
    }
    fflush(stdin);
    memset(mystr, 0, 9);
    mystr[0] = 'd';
    nextchar[3] = 0;
    i = 2;
    j = 1;
    while (1) {
        if (strlen(mystr) < 8 && i < strlen(input)) {
            nextchar[0] = input[i];
            nextchar[1] = input[i+1];
            nextchar[2] = input[i+2];
            mystr[j] = atoi(nextchar);
            i += 3;
            j++;
        }
        else
            break;

    }
    mystr[j] = 0;  // Null-terminate the string
    if (strcmp(mystr, "delabere") != 0) {
        no();
    }
    else {
        ok();
    }
    return 0;
}