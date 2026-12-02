#include <stdio.h>
int main(){
    float my_float = 4.5;
    double my_double = 0.3333333333;
    int my_int = 3;
    char my_char = 'C';
    printf("my float is: %.1f.\nmy double is: %f.\nmy int is: %i.\nmy char is: %c.\n", my_float, my_double, my_int, my_char );
    char z = 'Z';
    char i = 'i';
    char o = 'o';
    char n = 'n';
    
    printf("my name is %d%d%d%d%d\n", z, i, o, n);
    int fahrenheit = 75;
    int celsius = 25;
    int fah_covert = (celsius * 1.8) + 32;
    printf("the temperature in fahrenheit is: %i", fah_covert);
    return 0;
}
