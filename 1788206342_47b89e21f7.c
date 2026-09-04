#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

struct Shape* createShape(int shapeType) {
    if (shapeType == 1) {
        struct Shape *circle = (struct Shape*)malloc(sizeof(struct Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (shapeType == 2) {
        struct Shape *square = (struct Shape*)malloc(sizeof(struct Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;

    struct Shape *shape = createShape(choice);
    if (shape != NULL) {
        shape->draw();
    }

    struct Singleton *singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    free(shape);
    free(singleton);

    return 0;
}