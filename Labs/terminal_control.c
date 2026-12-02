#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
int main(){
    char * f_name = "/dev/tty";
    char buff[30] = "Hello Tuesday \n";
    int fd = open (f_name, O_WRONLY);

    if(fd < 0){
        printf("Error in opening the file %s \n", f_name);
        printf("%s \n", strerror(errno));
        perror("Error in open");
    }

    write(fd, buff, 17);
    close(fd);
    return 0;
}