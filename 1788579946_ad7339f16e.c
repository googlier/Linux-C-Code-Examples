#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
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
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    Shape shape;
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* circle = (Shape*)malloc(sizeof(Circle));
        circle->draw = Circle.draw;
        return circle;
    } else if (type == 'S') {
        Shape* square = (Shape*)malloc(sizeof(Square));
        square->draw = Square.draw;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Usage
    char shapeType = 'C' + rand() % 2; // Randomly choose between Circle and Square
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}