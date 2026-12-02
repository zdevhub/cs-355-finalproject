#include <stdio.h>

int main(int argc, char const *argv[]){
  char my_array[100] = {};
    fgets(my_array, 45, stdin);

    for (int i = 0; my_array[i] != '\0' && my_array[i] != '\n'; i++) {
        printf("%c\n", my_array[i]);
    }
}
