#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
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
    if (type == 'c') {
        Shape *circle = (Shape *)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        return circle;
    } else if (type == 's') {
        Shape *square = (Shape *)malloc(sizeof(Square));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

// Problem: Generate a random number between 1 and 100 and determine if it's even or odd. Use Singleton and Factory Design Patterns

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;

    Singleton *singletonInstance = getInstance(random_number);

    char type = (random_number % 2 == 0) ? 'c' : 's';

    Shape *shape = createShape(type);

    if (shape != NULL) {
        shape->draw();
    }

    free(singletonInstance);
    free(shape);

    return 0;
}