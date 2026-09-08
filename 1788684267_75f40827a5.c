#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
struct Singleton {
    int data;
    struct Singleton *instance;
};

struct Singleton* getInstance(int data) {
    static struct Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
struct Shape {
    void (*draw)(void);
};

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

struct Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        struct Shape *circle = (struct Shape*)malloc(sizeof(struct Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (shapeType == 'S') {
        struct Shape *square = (struct Shape*)malloc(sizeof(struct Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Singleton Pattern
    struct Singleton *singletonInstance = getInstance(42);
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Factory Pattern
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    struct Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    }

    return 0;
}