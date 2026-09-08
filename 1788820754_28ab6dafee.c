#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (type == 1) {
        factory->create = (int (*)(int))malloc(sizeof(int (*)(int)));
        *factory->create = (int (*)(int))getSingletonInstance;
    } else {
        factory->create = NULL;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = createFactory(rand() % 2 + 1);
    if (factory->create != NULL) {
        Singleton* instance = (Singleton*)factory->create(rand());
        printf("Singleton Value: %d\n", instance->value);
    } else {
        printf("Factory Error\n");
    }

    free(factory);

    return 0;
}