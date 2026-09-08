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
    int (*create)(void);
} Factory;

Factory* getFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (type == 1) {
        factory->create = getInstance;
    } else {
        factory->create = NULL;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = getFactory(rand() % 2 + 1);
    if (factory->create != NULL) {
        Singleton* singleton = factory->create();
        printf("Singleton Value: %d\n", singleton->value);
    } else {
        printf("Factory type not supported\n");
    }

    free(factory);

    return 0;
}