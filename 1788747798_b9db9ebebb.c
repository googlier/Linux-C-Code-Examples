#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct Singleton {
    int value;
    struct Singleton *instance[MAX_OBJECTS];
} Singleton;

Singleton *getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        for (int i = 0; i < MAX_OBJECTS; i++) {
            instance->instance[i] = NULL;
        }
    }
    return instance;
}

// Factory Pattern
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

Shape *createShape(char *shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape *circle = (Shape *)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape *square = (Shape *)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Usage
    char *shapeType = rand() % 2 == 0 ? "circle" : "square";
    Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}