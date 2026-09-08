#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if (type == 'C') {
        Circle* circle = (Circle*)shape;
        circle->shape.draw = drawCircle;
    } else if (type == 'S') {
        Square* square = (Square*)shape;
        square->shape.draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Example
    Singleton* singleton1 = getInstance(10);
    Singleton* singleton2 = getInstance(20);
    printf("Singleton Value: %d\n", singleton1->value); // Should print 10

    // Factory Pattern Example
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw(); // Should print either "Drawing Circle" or "Drawing Square"

    free(singleton1);
    free(singleton2);
    free(shape);

    return 0;
}