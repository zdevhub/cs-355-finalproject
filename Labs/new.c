#include <stdio.h>

int main(int argc, char const *argv[])
{
    printf("argc : %i \n", argc);

    for(int i = 0; i < argc ; i++){
        printf("arg values: %s \n", argv[i] );
    }

    return 0; // prints out variables input from user (get variable during runtime from cmd)
}