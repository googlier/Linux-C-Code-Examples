#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createCircle() {
    printf("Circle created\n");
}

void createSquare() {
    printf("Square created\n");
}

Factory* getFactory(int shape) {
    Factory* factory = malloc(sizeof(Factory));
    if (shape == 1) {
        factory->create = createCircle;
    } else if (shape == 2) {
        factory->create = createSquare;
    } else {
        factory->create = NULL;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    int shape = rand() % 2 + 1;
    Factory* factory = getFactory(shape);
    if (factory->create != NULL) {
        factory->create();
    } else {
        printf("Invalid shape\n");
    }

    free(factory);
    return 0;
}