#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double absolute(double a){
    if (a < 0){
        return -a;
    }
    return a;
}

struct Point
{
    double x;
    double y;
};

double distance(struct Point* point1, struct Point* point2)
{
    return sqrt(pow(absolute(point1->x - point2->x), 2) + pow(absolute(point1->y - point2->y), 2));
}

double area(struct Point* vertex1, struct Point* vertex2, struct Point* vertex3){
    return 0.5 * absolute(vertex1->x * vertex2->y - 
                            vertex2->x * vertex1->y + 
                            vertex2->x * vertex3->y -
                            vertex3->x * vertex2->y +
                            vertex3->x * vertex1->y -
                            vertex1->x * vertex3->y);
}

int main(){
    struct Point A;
    
    A.x = 2.5;
    A.y = 6;

    struct Point B;

    B.x = 1;
    B.y = 2.2;

    struct Point C;

    C.x = 10;
    C.y = 6;

    printf("%f\n%f", distance(&A, &B), area(&A, &B, &C));

    return 0;
}