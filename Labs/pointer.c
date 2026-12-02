#include <stdio.h>

int main()
{
    int value = 5;

    int *pointer = &value;

    * pointer = 100; // Go to the address pointer holds and change the value stored there to 100

    printf("%i\n", value);
    
    int my_array[5] = {1,2,3,4,5};
    printf("Elements of the array : %i \n", *(my_array + 1));
    return 0;
}

// This program shows you how to print a value in memory aka where a variable is in memory
