#include <stdio.h>
#include <string.h>

int main(){
    char string[256];
    fgets(string, 256, stdin);

    int dot_position = 0;
    for (; dot_position < strlen(string); dot_position++){
        if (string[dot_position] == '.'){
            break;
        }
    }

    printf("\"");
    dot_position -= 2;
    for (; dot_position >= 0; dot_position--){
        printf("%c", string[dot_position]);
    }
    printf("\"");
}