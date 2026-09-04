#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = val;
    }
    return instance.instance;
}

// Factory Pattern
typedef struct {
    int (*createInstance)(int);
} Factory;

Factory* createFactory() {
    Factory *factory = (Factory*)malloc(sizeof(Factory));
    factory->createInstance = getInstance;
    return factory;
}

int main() {
    srand(time(NULL));
    Factory *factory = createFactory();
    Singleton *singleton = factory->createInstance(rand() % 100);
    printf("Singleton value: %d\n", singleton->value);
    free(factory);
    return 0;
}