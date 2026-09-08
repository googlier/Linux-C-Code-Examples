#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char shapeType) {
    if (shapeType == 'C') return (Shape*)malloc(sizeof(Circle));
    if (shapeType == 'S') return (Shape*)malloc(sizeof(Square));
    return NULL;
}

int main() {
    srand(time(0));

    Shape* shape;
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';

    shape = createShape(shapeType);

    shape->draw();

    if (shapeType == 'C') free(shape);

    return 0;
}