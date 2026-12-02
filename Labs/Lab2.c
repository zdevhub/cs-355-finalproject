#include <stdio.h>

int main(int argc, char *argv[])
{
    printf("argc is: %d \n", argc);
    for (int i = 1; i < argc; i++) {
        char *word = argv[i];  // word and len declared inside here
        int len = 0;

        for (int j = 0; word[j] != '\0'; j++) { // loop until null
            char ch = word[j];
            if (ch >= 'A' && ch <= 'Z') {  // .lower()
                ch = (char)((int)ch + 32); // convert to ascii then add 32 to .lower()
            }
            if (ch < 'a' || ch > 'z') { // if .lower() continue
                continue;
            }

            word[len++] = ch;
            for (int k = 0; k < len; k++) {
                printf("%c", word[k]);
            }
            printf("\n");
        }
    }  // i loop closes here
    return 0;
}