#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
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

// Factory design pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    void (*draw)();
} Circle;

typedef struct Square {
    void (*draw)();
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        Shape* circle = (Shape*)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        return circle;
    } else if (shapeType == 'S') {
        Shape* square = (Shape*)malloc(sizeof(Square));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Singleton usage
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();
    printf("Singleton value: %d\n", singleton1->value);
    printf("Singleton is same instance: %s\n", (singleton1 == singleton2) ? "Yes" : "No");

    // Factory usage
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}