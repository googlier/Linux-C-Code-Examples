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
    void (*create)();
} Factory;

void createCircle() {
    printf("Circle created\n");
}

void createSquare() {
    printf("Square created\n");
}

Factory* getFactory(char* shape) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (strcmp(shape, "circle") == 0) {
        factory->create = createCircle;
    } else if (strcmp(shape, "square") == 0) {
        factory->create = createSquare;
    }
    return factory;
}

int main() {
    srand(time(0));

    // Using Singleton
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    // Using Factory
    Factory* factory = getFactory("circle");
    factory->create();

    free(factory);
    free(singleton);

    return 0;
}