#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape shape;
    void (*draw)(struct Circle*);
} Circle;

typedef struct Square {
    Shape shape;
    void (*draw)(struct Square*);
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "Circle") == 0) {
        Circle* circle = (Circle*) malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        return (Shape*) circle;
    } else if (strcmp(shapeType, "Square") == 0) {
        Square* square = (Square*) malloc(sizeof(Square));
        square->shape.draw = drawSquare;
        return (Shape*) square;
    }
    return NULL;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    singleton->data = 42;

    Shape* shapes[5];
    for (int i = 0; i < 5; i++) {
        if (rand() % 2 == 0) {
            shapes[i] = createShape("Circle");
        } else {
            shapes[i] = createShape("Square");
        }
    }

    for (int i = 0; i < 5; i++) {
        shapes[i]->draw(shapes[i]);
    }

    return 0;
}