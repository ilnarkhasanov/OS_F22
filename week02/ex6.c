#include <stdio.h>
#include <math.h>

void lower_bound_triangle(int height){
    for (int i = 1; i <= height; i++){
        for (int j = 1; j <= i; j++){
            fputc('*', stdout);
        }
        fputc('\n', stdout);
    }
}

void rotated_triangle(double width){
    int middle = ceil(width / 2);

    for (int i = 1; i <= middle; i++){
        for (int j = 1; j <= i; j++){
            fputc('*', stdout);
        }
        fputc('\n', stdout);
    }

    if (fmod(width, 2) == 0){
        for (int j = 1; j <= middle; j++){
            fputc('*', stdout);
        }
        fputc('\n', stdout);
    }

    for (int i = middle - 1; i >= 1; i--){
        for (int j = 1; j <= i; j++){
            fputc('*', stdout);
        }
        fputc('\n', stdout);
    }
}

void square(int side){
    for (int i = 0; i < side; i++){
        for (int j = 0; j < side; j++){
            fputc('*', stdout);
        }
        fputc('\n', stdout);
    }
}

int main(){
    square(7);
}