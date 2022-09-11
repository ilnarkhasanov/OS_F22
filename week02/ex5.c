#include <stdio.h>

int tribonacci(int number){
    if (number == 0) return 0;
    else if (number == 1 || number == 2) return 1;
    
    else {
        int a1 = 0;
        int a2 = 1;
        int a3 = 1;
        
        int a4;
        for (int iteration = 3; iteration <= number; iteration++){
            a4 = a1 + a2 + a3;

            a1 = a2;
            a2 = a3;
            a3 = a4;
        }

        return a4;
    }
}

int main(){
    printf("Argument 4: %d\n", tribonacci(4));
    printf("Argument 36: %d\n", tribonacci(36));

    return 0;
}