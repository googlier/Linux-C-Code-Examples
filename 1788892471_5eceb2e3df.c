#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createCircle() {
    printf("Circle created\n");
}

void createSquare() {
    printf("Square created\n");
}

Factory* createFactory(char shape) {
    if (shape == 'C') {
        return (Factory*) malloc(sizeof(Factory));
    } else if (shape == 'S') {
        return (Factory*) malloc(sizeof(Factory));
    }
    return NULL;
}

void setFactoryMethod(Factory* factory, char shape) {
    if (shape == 'C') {
        factory->create = createCircle;
    } else if (shape == 'S') {
        factory->create = createSquare;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getSingletonInstance();
    printf("Singleton data: %d\n", singleton->data);

    Factory* factory = createFactory('C');
    setFactoryMethod(factory, 'C');
    factory->create();

    free(factory);

    return 0;
}