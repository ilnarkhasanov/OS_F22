#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>

void revstr(char str1[]) {
    char tmp;  
      
    for (int i = 0; i < strlen(str1) / 2; i++)  
    {  
        tmp = str1[i];
        str1[i] = str1[strlen(str1) - i - 1];
        str1[strlen(str1) - i - 1] = tmp;
    }  
}  

bool proper_number(long long number, short ns){
    while (number != 0){
        if (number % 10 >= ns){
            return false;
        }
        number /= 10;
    }

    return true;
}

long long power(long long a, long long b){
    long long result = 1;
    for (int i = 0; i < b; i++){
        result *= a;
    }
    return result;
}

long long from_a_to_decimal(long long number_in_a, short a){
    long long decimal = 0;
    int degree_of_number_in_a = 0;

    while (number_in_a != 0){
        decimal += (number_in_a % 10) * power(a, degree_of_number_in_a);
        number_in_a /= 10;
        degree_of_number_in_a++;
    }

    return decimal;
}

char* from_decimal_to_b(long long decimal, short b){
    char* number_in_b = malloc(sizeof(char) * 64);
    int index_of_number_b = 0;

    while (decimal != 0){
        number_in_b[index_of_number_b] = '0' + (decimal % b);
        decimal /= b;
        index_of_number_b++;
    }

    revstr(number_in_b);

    return number_in_b;

    // long long number_in_b = 0;
    // int degree = 0;

    // while (decimal != 0){
    //     number_in_b += (decimal % b) * pow(10, degree);
    //     degree++;
    //     decimal /= b;
    // }

    // return number_in_b;
}

char* convert(long long number, short old_ns, short new_ns){
    return from_decimal_to_b(from_a_to_decimal(number, old_ns), new_ns);
}

int main(){
    char input[256];
    fgets(input, 256, stdin);
    
    long long old_number; 
    short old_ns;
    short new_ns;
    sscanf(input, "%lld %hi %hi", &old_number, &old_ns, &new_ns);

    if (!proper_number(old_number, old_ns) ||
        old_ns < 2 || old_ns > 10 ||
        new_ns < 2 || new_ns > 10){
        puts("cannot convert!");
        return -1;
    }

    printf("%s", convert(old_number, old_ns, new_ns));
    return 0;
}