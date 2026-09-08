#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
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

void drawCircle(void) {
    printf("Circle drawn\n");
}

void drawSquare(void) {
    printf("Square drawn\n");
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

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}