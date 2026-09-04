#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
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

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle(Shape* shape) {
    Circle* circle = (Circle*)shape;
    printf("Drawing a circle with data: %d\n", getInstance()->data);
}

void drawSquare(Shape* shape) {
    Square* square = (Square*)shape;
    printf("Drawing a square with data: %d\n", getInstance()->data);
}

Shape* createCircle() {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createSquare() {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    return (Shape*)square;
}

int main() {
    srand(time(NULL));

    Shape* shapes[2];
    shapes[0] = createCircle();
    shapes[1] = createSquare();

    for (int i = 0; i < 2; i++) {
        shapes[i]->draw(shapes[i]);
    }

    for (int i = 0; i < 2; i++) {
        free(shapes[i]);
    }

    return 0;
}