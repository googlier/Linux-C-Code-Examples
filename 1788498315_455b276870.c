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

void createProductA(void) {
    printf("Product A Created\n");
}

void createProductB(void) {
    printf("Product B Created\n");
}

Factory* getFactory(int type) {
    static Factory factoryA = {createProductA};
    static Factory factoryB = {createProductB};
    if (type == 0) {
        return &factoryA;
    } else {
        return &factoryB;
    }
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    Factory* factory = getFactory(rand() % 2);
    factory->create();

    return 0;
}