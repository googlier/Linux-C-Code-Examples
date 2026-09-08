#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int type;
    int (*create)();
} Factory;

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->type = type;
    factory->create = (type == 1) ? getInstance : NULL;
    return factory;
}

int main() {
    srand(time(0));
    int type = rand() % 2 + 1;
    Factory* factory = createFactory(type);
    Singleton* singleton = factory->create(42);
    printf("Singleton Data: %d\n", singleton->data);
    free(factory);
    return 0;
}