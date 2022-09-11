#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

bool proper_number(long long number, short ns){
    while (number != 0){
        if (number % 10 >= ns){
            return false;
        }
        number /= 10;
    }

    return true;
}

long long from_a_to_decimal(long long number_in_a, short a){
    long long decimal = 0;
    int degree_of_number_in_a = 0;

    while (number_in_a != 0){
        decimal += (number_in_a % 10) * pow(a, degree_of_number_in_a);
        number_in_a /= 10;
        degree_of_number_in_a++;
    }

    return decimal;
}

long long from_decimal_to_b(long long decimal, short b){
    long long number_in_b = 0;
    int degree = 0;

    while (decimal != 0){
        number_in_b += (decimal % b) * pow(10, degree);
        degree++;
        decimal /= b;
    }

    return number_in_b;
}

long long convert(long long number, short old_ns, short new_ns){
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

    printf("%lld", convert(old_number, old_ns, new_ns));
    return 0;
}