#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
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
    printf("Drawing a circle\n");
}

void drawSquare() {
    printf("Drawing a square\n");
}

Shape* createShape(char shapeType) {
    Shape* shape;
    if (shapeType == 'C') {
        shape = (Circle*)malloc(sizeof(Circle));
        ((Circle*)shape)->base.draw = drawCircle;
    } else if (shapeType == 'S') {
        shape = (Square*)malloc(sizeof(Square));
        ((Square*)shape)->base.draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();

    return 0;
}