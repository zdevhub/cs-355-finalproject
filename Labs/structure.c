#include <stdio.h>


struct Students { // Can be declared outside of main and functions
    char * name ; // attribute 1
    unsigned int age; // attribute 2
    char grade; // attribute 3
};// s1, s2, s3, s4 Another way



void print_a_structure(struct Students * stu) { // (keyword "struct", name of struct, variable name to call values)
   // printf("Name is: %s\n", stu.name);  // function to print all variables in one go. this is inefficient because it takes two spots in memory per reference
    printf("Age is: %i\n", stu -> age); // pointer "->" (pointers are more memory efficient on larger programs) 
    printf("Grade is: %c\n\n", (*stu).grade); // dereference
}

int main(int argc, char const *argv[])
{
    
    struct Students s1;
    struct Point
    {
        int x;
        int y;
    };
    struct Students s1, s2, s3, s4 ; // One way
    
    
    s1.name = "Kem" ;
    s1.age = 50;
    s1.grade = 'A';
    
    s2.name = "Jhaelin" ;
    s2.age = 16 ;
    s2.grade = 'F';
    
    s3.name = "Michael" ;
    s3.age = 20 ;
    s3.grade = 'C';
    
    s4.name = "Gavin" ;
    s4.age = 24 ;
    s4.grade = 'D';
    
     /* print_a_structure(s1); print_a_structure(s1, s2, etc) doesn't work (too many arguments passed) 
    print_a_structure(s2); // For multiple bodies of data, have to pass the data one line at a time */
    print_a_structure(&s3);
    // print_a_structure(s4);
    // printf("%s\n%d\n%c\n", s2.name, s2.age, s2.grade); prints individual values in a print statement
    
    
    return 0;
}
