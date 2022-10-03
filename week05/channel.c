#include <stdio.h>
#include <unistd.h>
#include <string.h>
int main(){
    int fd[2];

    char message[256];
    char buffer[256];

    pipe(fd);

    switch (fork())
    {
    case 0:
        // Subscriber

        read(fd[0], buffer, 256);

        printf("%s\n", buffer);

        close(fd[0]);

    default:
        // Publisher

        fgets(message, 256, stdin);

        write(fd[1], message, 256);
        close(fd[1]);

        break;
    }
}