#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory design pattern
typedef struct {
    void (*create)(int);
} ShapeFactory;

void CircleFactory(int radius) {
    printf("Circle with radius: %d\n", radius);
}

void SquareFactory(int side) {
    printf("Square with side: %d\n", side);
}

void createShape(ShapeFactory* factory, int type) {
    if (type == 0) {
        factory->create(5);
    } else {
        factory->create(10);
    }
}

int main() {
    srand(time(0));
    ShapeFactory factory;
    if (rand() % 2 == 0) {
        factory.create = CircleFactory;
    } else {
        factory.create = SquareFactory;
    }
    createShape(&factory, rand() % 2);
    return 0;
}