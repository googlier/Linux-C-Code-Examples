#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        if (MAX_INSTANCE > 0) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = value;
            instance->instance = instance;
            MAX_INSTANCE--;
        }
    }
    return instance;
}

// Factory Design Pattern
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
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        return (Shape*)circle;
    } else if (type == 'S') {
        Square* square = (Square*)malloc(sizeof(Square));
        square->shape.draw = drawSquare;
        return (Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';

    Shape* shape = createShape(shapeType);
    shape->draw();

    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}