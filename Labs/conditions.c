#include <stdio.h>
int main(){
    for (int i = 0; i <= 100; i++){
        if (i % 2){
            printf("%i\n", i);
        }
    }
    for (int i = 1; i <= 100;i = i+2){
        printf("%i\n", i);
    }
    printf("");
    
    return 0;
}