#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int number;
} Shape;

Shape* createShape(int type) {
    if (type == 1) {
        return (Shape*)malloc(sizeof(Shape));
    } else if (type == 2) {
        return (Shape*)malloc(sizeof(Shape));
    }
    return NULL;
}

void destroyShape(Shape* shape) {
    free(shape);
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Using Factory Pattern
    Shape* shape = createShape(rand() % 2 + 1);
    if (shape != NULL) {
        shape->number = rand() % 10;
        printf("Shape Number: %d\n", shape->number);
        destroyShape(shape);
    }

    return 0;
}