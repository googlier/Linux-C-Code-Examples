#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int *getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Factory Method Pattern
typedef struct {
    void (*generate)();
} Shape;

void circle() {
    printf("Generated a Circle\n");
}

void square() {
    printf("Generated a Square\n");
}

Shape *factory(char type) {
    if (type == 'c') {
        Shape *shape = (Shape *)malloc(sizeof(Shape));
        shape->generate = circle;
        return shape;
    } else if (type == 's') {
        Shape *shape = (Shape *)malloc(sizeof(Shape));
        shape->generate = square;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    int *singletonInstance = getInstance();
    printf("Singleton Instance Value: %d\n", *singletonInstance);

    // Factory Method Pattern Usage
    char shapeType = rand() % 2 == 0 ? 'c' : 's';
    Shape *shape = factory(shapeType);
    if (shape != NULL) {
        shape->generate();
    }

    return 0;
}