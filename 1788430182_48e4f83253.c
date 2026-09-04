#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton pattern implementation
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->data = rand() % MAX;
    }
    return instance;
}

// Factory pattern implementation
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    int radius;
} Circle;

typedef struct Square {
    Shape shape;
    int side;
} Square;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createCircle(int radius) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    circle->radius = radius;
    return (Shape*)circle;
}

Shape* createSquare(int side) {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    square->side = side;
    return (Shape*)square;
}

int main() {
    srand(time(NULL));

    // Singleton usage
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();
    printf("Singleton data: %d\n", singleton1->data);
    printf("Singleton instances: %p, %p\n", singleton1, singleton2);

    // Factory pattern usage
    Shape* shape1 = createCircle(5);
    shape1->draw();
    Shape* shape2 = createSquare(10);
    shape2->draw();

    free(shape1);
    free(shape2);

    return 0;
}