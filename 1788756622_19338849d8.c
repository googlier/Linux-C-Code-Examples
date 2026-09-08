#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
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

Shape* createShape(int shapeType) {
    if (shapeType == 0) {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->base.draw = drawCircle;
        return (Shape*)circle;
    } else {
        Square* square = (Square*)malloc(sizeof(Square));
        square->base.draw = drawSquare;
        return (Shape*)square;
    }
}

int main() {
    srand(time(NULL));
    Shape* shape1 = createShape(rand() % 2);
    shape1->draw();
    Shape* shape2 = createShape(rand() % 2);
    shape2->draw();
    if (shape1 == shape2) {
        printf("Both shapes are the same instance\n");
    } else {
        printf("Shapes are different instances\n");
    }
    free(shape1);
    free(shape2);
    return 0;
}