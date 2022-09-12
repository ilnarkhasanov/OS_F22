#include <stdio.h>
#include <string.h>
#include <ctype.h>

int count(char word[], char letter){
    int number_of_occurences = 0;

    for (int index_of_letter = 0; index_of_letter < strlen(word); index_of_letter++){
        if (tolower(word[index_of_letter]) == tolower(letter)){
            number_of_occurences++;
        }
    }

    return number_of_occurences;
}

void countAll(char word[]){
    for (int index_of_letter = 0; index_of_letter < strlen(word) - 1; index_of_letter++){
        printf("%c: %d", word[index_of_letter], count(word, word[index_of_letter]));

        if (index_of_letter < strlen(word) - 2)
            fputs(", ", stdout);
    }
}

int main(){
    char string[256];
    fgets(string, 256, stdin);

    countAll(string);

    return 0;
}