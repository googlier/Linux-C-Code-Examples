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
    char type = rand() % 2 == 0 ? 'C' : 'S';

    Shape* shape = createShape(type);
    if (shape != NULL) {
        ((void (*)())shape)();
    } else {
        printf("Unknown shape type\n");
    }

    Singleton* singleton = getInstance();
    singleton->data = 42;
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}