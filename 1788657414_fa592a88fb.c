#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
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
        Shape* circle = (Shape*)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        ((Circle*)circle)->radius = rand() % 10;
        return circle;
    } else if (type == 'S') {
        Shape* square = (Shape*)malloc(sizeof(Square));
        square->draw = drawSquare;
        ((Square*)square)->side = rand() % 10;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Shape* shapes[5];
    for (int i = 0; i < 5; i++) {
        shapes[i] = createShape(rand() % 2 == 0 ? 'C' : 'S');
        shapes[i]->draw();
        free(shapes[i]);
    }

    free(singleton);
    return 0;
}