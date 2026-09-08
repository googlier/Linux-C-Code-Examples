#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100; // Initialize value with a random number between 0 and 99
    return &instance;
}

// Factory pattern implementation
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    Shape base;
} Circle;

typedef struct Square {
    Shape base;
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "Circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Circle));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "Square") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Square));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(0)); // Seed for random number generation
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Shape* shape = createShape("Circle");
    shape->draw();

    shape = createShape("Square");
    shape->draw();

    free(shape); // Free allocated memory

    return 0;
}