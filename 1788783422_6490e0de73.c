#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton pattern implementation
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

// Factory pattern implementation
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

Shape* createCircle(void) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createSquare(void) {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    return (Shape*)square;
}

int main() {
    srand(time(0));
    int random = rand() % 2;

    Shape* shape;
    if (random == 0) {
        shape = createCircle();
    } else {
        shape = createSquare();
    }

    shape->draw();

    Singleton* singleton = getInstance(random);
    printf("Singleton data: %d\n", singleton->data);

    free(shape);
    free(singleton);

    return 0;
}