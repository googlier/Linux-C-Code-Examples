#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    Shape base;
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    Shape base;
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char type) {
    if (type == 'c') {
        Shape* shape = (Shape*)malloc(sizeof(Circle));
        ((Circle*)shape)->base.draw = Circle_draw;
        return shape;
    } else if (type == 's') {
        Shape* shape = (Shape*)malloc(sizeof(Square));
        ((Square*)shape)->base.draw = Square_draw;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(0));
    char type = rand() % 2 == 0 ? 'c' : 's';
    Shape* shape = createShape(type);
    shape->draw();
    if (type == 'c') {
        free((Circle*)shape);
    } else {
        free((Square*)shape);
    }
    return 0;
}