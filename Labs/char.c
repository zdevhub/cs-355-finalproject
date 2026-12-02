#include <stdio.h>
#include <string.h>

int main(int argc, char const *argv[])
{
    char * my_pointer = &"Hello"; // How to define a string in C
    printf("%s\n", my_pointer);
    char my_String_array[10] = "Class";
    printf("%s \n", my_String_array);
    
    int length = strlen(my_String_array);

    for(int i = 0; i < length; i++){
        printf("%c", my_String_array[i]);
        printf("%p\n", my_String_array[i]);
    }
    return 0;
}


