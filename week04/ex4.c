#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char* argv[]){
    char command[256];

    while (1){
        fgets(stdin, 256, command);

        system(command);
    }
}