#include <stdlib.h>
#include <dirent.h>
#include <stdio.h>
 
int main() {
    DIR* ptr = opendir("/");
 
    if (ptr == NULL)
        return 1;
 
    struct dirent *dirent;
    while ((dirent = readdir(ptr)) != NULL)
        printf("%s\n", dirent->d_name);
 
    return 0;
}