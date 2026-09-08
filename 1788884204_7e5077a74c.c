#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point center;
    int radius;
} Circle;

void calculateArea(Circle *circle) {
    double area = 3.14 * circle->radius * circle->radius;
    printf("Area of the circle: %f\n", area);
}

void calculatePerimeter(Circle *circle) {
    double perimeter = 2 * 3.14 * circle->radius;
    printf("Perimeter of the circle: %f\n", perimeter);
}

int main() {
    srand(time(NULL));
    Circle circle;
    circle.center.x = rand() % 100;
    circle.center.y = rand() % 100;
    circle.radius = rand() % 50 + 1;
    printf("Circle Center: (%d, %d), Radius: %d\n", circle.center.x, circle.center.y, circle.radius);
    calculateArea(&circle);
    calculatePerimeter(&circle);
    return 0;
}