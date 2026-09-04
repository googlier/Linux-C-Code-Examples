#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct {
    int (*create)(int);
} ShapeFactory;

typedef struct {
    int area;
} Shape;

int Circle_create(int radius) {
    Shape *circle = (Shape *)malloc(sizeof(Shape));
    circle->area = radius * radius * 3.14;
    return circle->area;
}

int Square_create(int side) {
    Shape *square = (Shape *)malloc(sizeof(Shape));
    square->area = side * side;
    return square->area;
}

ShapeFactory circle_factory = {Circle_create};
ShapeFactory square_factory = {Square_create};

// Strategy Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int Addition(int a, int b) {
    return a + b;
}

int Subtraction(int a, int b) {
    return a - b;
}

Strategy addition_strategy = {Addition};
Strategy subtraction_strategy = {Subtraction};

int main() {
    srand(time(NULL));

    int choice1 = rand() % 2; // 0 for Circle, 1 for Square
    int choice2 = rand() % 2; // 0 for Addition, 1 for Subtraction

    int value1 = rand() % 10;
    int value2 = rand() % 10;

    int area = (choice1 == 0) ? circle_factory.create(value1) : square_factory.create(value1);
    int result = (choice2 == 0) ? addition_strategy.execute(value1, value2) : subtraction_strategy.execute(value1, value2);

    printf("Area: %d, Result: %d\n", area, result);

    return 0;
}