#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
            instance->instance = instance;
        }
    }
    return instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char *shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape *circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape *square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Singleton *singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Shape *shape = createShape("circle");
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    shape = createShape("square");
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}