#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>

#include <stdio.h>

int main(){
    printf("File —– Hard Links\n");

    DIR* dir;
    struct dirent* entry;
    struct dirent* entries[1024];
    int entry_index = 0;

    dir = opendir(".");

    while ((entry = readdir(dir)) != NULL)
    {
        entries[entry_index] = entry;
        entry_index++;
    }

    for (int i = 0; i < entry_index; i++){
        int appearances = 0;
        for (int j = 0; j < entry_index; j++){
            if (entries[i]->d_ino == entries[j]->d_ino){
                appearances++;
            }
        }

        if (appearances >= 2){
            printf("%s —– ", entries[i]->d_name);
            for (int j = 0; j < entry_index; j++){
                if (entries[i]->d_ino == entries[j]->d_ino){
                    printf("%s", entries[j]->d_name);
                    appearances--;
                    if (appearances > 0){
                        printf(", ");
                    }
                    else{
                        printf("\n");
                        break;
                    }
                }
            }
        }
    }

    closedir(dir);
}