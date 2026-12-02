#include <stdio.h>



void pass_by_reference(int *v){
    printf("Value of v : %i \n", *v);
    *v = *v + 1;
    printf("Value of v after increment : %i \n", *v);
}
int main()
{
    int my_array[5] = {1,2,3,4,5} ;
    //printf("%i\n", my_array[0]);
    
    int *pointer = &my_array[0];
    printf("%i\n", pointer);
    int length = sizeof(my_array) / sizeof(my_array[0]);
    
    for (int i = 0; i < length; i++ ){
        printf("Location in memory: %i\n. Number: %i\n", &my_array[i], my_array[i]);

    }
    int temp = 70;
    pass_by_reference(&temp);
    printf("Value of temp: %i \n", temp);
    return 0;
}

