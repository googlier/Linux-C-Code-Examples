#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON
#ifdef SINGLETON
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}
#endif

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

Shape* createCircle(int radius) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    circle->radius = radius;
    return (Shape*)circle;
}

Shape* createSquare(int side) {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    square->side = side;
    return (Shape*)square;
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Shape* shape;
    if (choice == 0) {
        shape = createCircle(rand() % 10);
    } else {
        shape = createSquare(rand() % 10);
    }

    shape->draw();

#ifdef SINGLETON
    Singleton* singleton = getInstance();
    singleton->value = 42;
    printf("Singleton Value: %d\n", singleton->value);
#endif

    return 0;
}