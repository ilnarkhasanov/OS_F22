#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

int main(int argc, char *argv[]){
    printf("Publisher:\n");

    char message[1024];
    int n = atoi(argv[1]);
    int fd;
    
    fd = open("/tmp/ex1", O_WRONLY);

    if (fd == -1){
        return 1;
    }

    while (1){
        fgets(message, 1024, stdin);

        for (int i = 0; i < n; i++){
            if (write(fd, message, 1024) == -1){
                printf("here");
                return 1;
            }

            usleep(1000);
        }
    }
    
    close(fd);
}