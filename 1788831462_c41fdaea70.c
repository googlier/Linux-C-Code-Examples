#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int value;
} Shape;

Shape* createShape(int type) {
    if (type == 1) {
        return (Shape*)malloc(sizeof(Shape));
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Shape* shape = createShape(1);
    if (shape != NULL) {
        shape->value = rand() % 100;
        printf("Shape Value: %d\n", shape->value);
        free(shape);
    }

    return 0;
}