#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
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

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Circle));
        ((Circle*)circle)->base.draw = Circle_draw;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Square));
        ((Square*)square)->base.draw = Square_draw;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory
    Shape* shape = createShape("circle");
    shape->draw();
    free(shape);

    shape = createShape("square");
    shape->draw();
    free(shape);

    return 0;
}