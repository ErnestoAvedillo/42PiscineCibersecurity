#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int ___syscall_malloc()
    {
        printf("Nope.\n");
        exit(1);
    }

int ____syscall_malloc()
    {
        printf("Good job.\n");
    }

int main() {
    char my_char[4];
    char input[24];
    int val;
    char text[9];
    int i;
    int j;
    printf("Please enter key: \n");
    val = scanf("%23s", input);
    if (val != 1) {
        ___syscall_malloc();
    }
    if (input[1] != '2')
        ___syscall_malloc();
    if (input[0] != '4')
        ___syscall_malloc();
    memset(text, 0, sizeof(text));
    text[0] = '*';
    i=2;
    j=1;
    my_char[3] = '\0';
    while (1)
    {
        if (strlen(text) >= 8 || i > strlen(input))
            break;
        my_char[0] = input[i+0];
        my_char[1] = input[i+1];
        my_char[2] = input[i+2];
        text[j]  = atoi(my_char);
        j++;
        i += 3;
    }
    strcmp(text, "********");
    switch(strcmp(text, "********"))
    {
        case -2:
            ___syscall_malloc();
            break;
        case -1:
            ___syscall_malloc();
            break;
        case 0:
            ____syscall_malloc();
            break;
        case 1:
            ___syscall_malloc();
            break;
        case 2:
            ___syscall_malloc();
            break;
        case 3:
            ___syscall_malloc();
            break;
        case 4:
            ___syscall_malloc();
            break;
        case 5:
            ___syscall_malloc();
            break;
        case 115:
            ___syscall_malloc();
            break;
        default:
            ___syscall_malloc();
            break;
    }
    return 0;
}