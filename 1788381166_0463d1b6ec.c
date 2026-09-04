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
    int (*create)();
} Factory;

Factory* createFactory() {
    static Factory factory = {getInstance};
    return &factory;
}

int main() {
    srand(time(0));
    Factory* factory = createFactory();
    Singleton* singleton = factory->create();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}