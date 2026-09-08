#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.value = val;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Circle *circle = (Circle*) malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        return (Shape*) circle;
    } else if (type == 'S') {
        Square *square = (Square*) malloc(sizeof(Square));
        square->shape.draw = drawSquare;
        return (Shape*) square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape *shape = createShape(shapeType);
    shape->draw();
    if (shapeType == 'C') {
        free(shape);
    }
    return 0;
}