#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Point
{
    int x;
    int y;
};

double distance(struct Point* point1, struct Point* point2)
{
    return sqrt(pow(abs(point1->x) - abs(point2->x), 2) + pow(abs(point1->y) - abs(point2->y), 2));
}

double area(struct Point* vertex1, struct Point* vertex2, struct Point* vertex3){
    return 1 / 2 * (vertex1.x * vertex2.y - vertex2.x * vertex1.y + vertex)
}

int main(){
    struct Point p1;
    
    p1.x = 1;
    p1.y = 1;

    struct Point p2;

    p2.x = 2;
    p2.y = 2;

    printf("%f", distance(&p1, &p2));
}