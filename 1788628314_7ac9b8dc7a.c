#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory Design Pattern
typedef struct {
    void (*print)(int);
} Shape;

void Circle_print(int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (abs(i - size / 2) + abs(j - size / 2) <= size / 2) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void Square_print(int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("*");
        }
        printf("\n");
    }
}

Shape* createShape(char* type, int size) {
    if (strcmp(type, "Circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->print = Circle_print;
        return circle;
    } else if (strcmp(type, "Square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->print = Square_print;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char* shapes[2] = {"Circle", "Square"};
    int size = rand() % 5 + 5;
    Shape* shape = createShape(shapes[rand() % 2], size);
    shape->print(size);
    free(shape);
    return 0;
}