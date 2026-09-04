#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        return (Shape*)drawCircle;
    } else if (type == 'S') {
        return (Shape*)drawSquare;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Example
    Singleton *singletonInstance = getInstance(42);
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Factory Example
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        (*shape)();
    } else {
        printf("Unknown Shape Type\n");
    }

    return 0;
}