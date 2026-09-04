#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*generate)(int);
} Shape;

void CircleGenerate(int size) {
    printf("Drawing Circle with size %d\n", size);
}

void SquareGenerate(int size) {
    printf("Drawing Square with size %d\n", size);
}

Shape* createShape(char type) {
    if (type == 'c') {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->generate = CircleGenerate;
        return circle;
    } else if (type == 's') {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->generate = SquareGenerate;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Shape* shape = choice ? createShape('c') : createShape('s');
    shape->generate(rand() % 10);
    printf("Singleton value: %d\n", getInstance()->value);
    return 0;
}