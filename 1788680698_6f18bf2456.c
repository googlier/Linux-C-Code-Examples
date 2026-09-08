#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory Pattern
typedef struct {
    void (*create)(int*, int);
} Shape;

void Square(int *arr, int size) {
    for(int i = 0; i < size; i++) {
        arr[i] = i * i;
    }
}

void Circle(int *arr, int size) {
    for(int i = 0; i < size; i++) {
        arr[i] = i * i * i;
    }
}

Shape *Factory(char type) {
    Shape *shape = (Shape*)malloc(sizeof(Shape));
    if(type == 'S') {
        shape->create = Square;
    } else {
        shape->create = Circle;
    }
    return shape;
}

int main() {
    srand(time(0));
    char shapeType = 'S' + (rand() % 2);
    Shape *shape = Factory(shapeType);

    int numbers[SIZE];
    shape->create(numbers, SIZE);

    for(int i = 0; i < SIZE; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    free(shape);
    return 0;
}