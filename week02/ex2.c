#include <stdio.h>
#include <string.h>

int main(){
    char string[256];
    char symbol;
    int index_of_string = 0;
    while((symbol = getchar()) != '\n' && symbol != EOF) {
        string[index_of_string] = symbol;
        index_of_string++;
    }

    int dot_position = 0;
    for (; dot_position < strlen(string); dot_position++){
        if (string[dot_position] == '.'){
            break;
        }
    }

    printf("\"");
    dot_position--;
    for (; dot_position >= 0; dot_position--){
        printf("%c", string[dot_position]);
    }
    printf("\"");
}