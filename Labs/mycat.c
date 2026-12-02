#include <stdio.h>      
#include <fcntl.h>      
#include <unistd.h>     

#define BUFFERSIZE 48   
#define LINESIZE 4096   


struct settings {
    int show_ends;      
    int number;         
    int squeeze;        
    int line_number;    
    int mid_line;       
};


int is_space(char c);
int is_blank(char line[], int length);
void print_line(struct settings *opts, char line[], int length, int end_of_line);
int print_file(struct settings *opts, char *filename);
void print_usage(char *program_name);

int main(int argc, char *argv[])
{
    struct settings opts = {0, 0, 0, 1, 0};   
    int i;
    int status = 0;

    
    for (i = 1; i < argc && argv[i][0] == '-'; i++) {
        for (int j = 1; argv[i][j] != '\0'; j++) {    
            switch (argv[i][j]) {
            case 'e':
                opts.show_ends = 1;
                break;
            case 'n':
                opts.number = 1;
                break;
            case 's':
                opts.squeeze = 1;
                break;
            default:
                fprintf(stderr, "%s: invalid option -- '%c'\n", argv[0], argv[i][j]);
                print_usage(argv[0]);
                return 1;
            }
        }
    }


    if (i >= argc) {
        print_usage(argv[0]);
        return 1;
    }

    /* print every file; if one fails, report it and keep going */
    for ( ; i < argc; i++) {
        if (print_file(&opts, argv[i]) != 0)
            status = 1;
    }

    return status;
}


void print_usage(char *program_name)
{
    fprintf(stderr, "usage: %s [-ens] file1 [file2 ...]\n", program_name);
}


int is_space(char c)
{
    if (c == ' ' || c == '\t' || c == '\r')
        return 1;
    return 0;
}


int is_blank(char line[], int length)
{
    for (int i = 0; i < length; i++) {
        if (!is_space(line[i]))
            return 0;
    }
    return 1;
}


void print_line(struct settings *opts, char line[], int length, int end_of_line)
{
    if (!opts->mid_line) {
        
        if (opts->squeeze && end_of_line && is_blank(line, length))
            return;

        
        if (opts->number) {
            printf("%6d\t", opts->line_number);
            opts->line_number++;
        }
    }

    line[length] = '\0';        
    printf("%s", line);

    if (end_of_line) {
        if (opts->show_ends)
            printf("$");        
        printf("\n");
        opts->mid_line = 0;
    } else {
        opts->mid_line = 1;
    }
}


int print_file(struct settings *opts, char *filename)
{
    int fd, bytes_read;
    char buf[BUFFERSIZE];       
    char line[LINESIZE];        
    int length = 0;            
    if ((fd = open(filename, O_RDONLY)) == -1) {
        perror(filename);       
        return 1;
    }

    
    while ((bytes_read = read(fd, buf, BUFFERSIZE)) > 0) {
        
        for (int i = 0; i < bytes_read; i++) {
            if (buf[i] == '\n') {
                print_line(opts, line, length, 1);  
                length = 0;
            } else {
                if (length == LINESIZE - 1) {       
                    print_line(opts, line, length, 0);
                    length = 0;
                }
                line[length] = buf[i];
                length++;
            }
        }
    }

    if (bytes_read == -1) {
        perror(filename);
        close(fd);
        return 1;
    }
    if (length > 0 || opts->mid_line)
        print_line(opts, line, length, 1);

    if (close(fd) == -1) {
        perror(filename);
        return 1;
    }
    return 0;
}
