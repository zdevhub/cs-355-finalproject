#include <stdio.h>
#include <math.h>

int area_of_a_square (int);
int area_of_a_rectangle (int, int);
void demo (int);
int main(){
    
    int val = 25;
    float answer = sqrt(val);
    printf("%.2f\n", answer);
    int A = area_of_a_square(5);
    printf("%i\n", A);
    int B = area_of_a_rectangle(5, 3);
    printf("%i\n", B);
    demo(5);
    
    
    return 0;
    
}

int area_of_a_square (int length){
    
    int area = length * length;

    
    return area;
}
int area_of_a_rectangle (int length, int width){

    int area = length * width;
    return area;
}
void demo (int length){
    int area = length * length;
    printf("%i\n", area);
}

