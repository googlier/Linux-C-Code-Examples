#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int*);
} Factory;

void createSingleton(int* value) {
    *value = getInstance()->value;
}

Factory* getFactory() {
    static Factory factory = {createSingleton};
    return &factory;
}

int main() {
    srand(time(NULL));
    getInstance()->value = rand() % 100;

    Factory* factory = getFactory();
    int value;
    factory->create(&value);

    printf("Random value from Singleton: %d\n", value);

    return 0;
}