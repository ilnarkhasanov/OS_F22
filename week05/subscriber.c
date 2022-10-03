#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

int main(){
    char message[1024];
    int fd;
    
    fd = open("/tmp/ex1", O_RDONLY);

    while (1){
        int r = read(fd, message, 1024);

        if (fd == -1){
            return 1;
        }

        if (r == -1){
            return 1;
        }

        if (r == 0){
            return 0;
        }

        printf("here");
        usleep(3000);

        fputs(message, stdout);
    }   
    
    close(fd);
}