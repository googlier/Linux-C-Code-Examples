#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        srand(time(NULL));
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* getFactory() {
    static Factory factory = {getInstance};
    return &factory;
}

int main() {
    Factory* factory = getFactory();
    Singleton* singleton = factory->createInstance();
    printf("Data: %d\n", singleton->data);
    return 0;
}