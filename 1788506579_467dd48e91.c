#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*fetchData)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.fetchData == NULL) {
        instance.fetchData = &getData;
    }
    return &instance;
}

int getData(Singleton* self) {
    return (rand() % 100) + 1;
}

// Factory Pattern
typedef struct {
    int (*create)(int);
} Factory;

Factory* createFactory() {
    static Factory factory = {0};
    if (factory.create == NULL) {
        factory.create = &createObject;
    }
    return &factory;
}

int createObject(int value) {
    Singleton* instance = getInstance();
    instance->data = value;
    return instance->data;
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory();
    int value = factory->create(rand() % 100);
    printf("Random Value: %d\n", value);
    return 0;
}