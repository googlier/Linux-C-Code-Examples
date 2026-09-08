#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE(type) ((type*)1)

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0};
    return &instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (type == 'S') {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapeType = 'C' + (rand() % 2); // Randomly choose between 'C' (Circle) and 'S' (Square)

    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw(shape);
        free(shape);
    }

    Singleton* instance = getInstance();
    if (instance != NULL) {
        instance->value = 42;
        printf("Singleton Value: %d\n", instance->value);
    }

    return 0;
}