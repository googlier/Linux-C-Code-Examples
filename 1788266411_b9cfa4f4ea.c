#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Factory Method Pattern
typedef struct {
    void (*create)();
} Factory;

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    switch (type) {
        case 1:
            factory->create = getInstance;
            break;
        default:
            factory->create = NULL;
            break;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = createFactory(1);
    if (factory->create != NULL) {
        Singleton* singleton = factory->create();
        printf("Singleton Value: %d\n", singleton->value);
    } else {
        printf("Factory not created\n");
    }

    return 0;
}