#include <stdio.h>

int area_of_a_rectangle(int, int, int, int);
void area_of_square(int);

int main(){
    
    int A = area_of_a_rectangle(8,10,4,3);
    printf("%i\n", A);

    return 0;
}
int area_of_a_rectangle(int length1, int width1, int length2, int width2){
    int area = length1 * width1;
    int area2 = length2 * width2;
    int highlight_area = area - area2;
    return highlight_area;
}

void area_of_square(int length){
    
}