#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->instance = instance;
        instance->data = rand() % ARRAY_SIZE;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(int type) {
    Shape *shape = (Shape*)malloc(sizeof(Shape));
    if (shape == NULL) {
        return NULL;
    }
    switch (type) {
        case 1:
            shape->draw = drawCircle;
            break;
        case 2:
            shape->draw = drawSquare;
            break;
        default:
            free(shape);
            return NULL;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Using Factory Method Pattern
    int shapeType = rand() % 2 + 1;
    Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw(shape);
        free(shape);
    }

    return 0;
}