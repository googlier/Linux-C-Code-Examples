#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Method Pattern
typedef struct {
    void (*create)(void);
} FactoryMethod;

void createProductA(void) {
    printf("Product A created\n");
}

void createProductB(void) {
    printf("Product B created\n");
}

FactoryMethod* getFactoryMethod(char type) {
    static FactoryMethod factoryMethods[2];
    static int initialized = 0;
    if (!initialized) {
        factoryMethods[0].create = createProductA;
        factoryMethods[1].create = createProductB;
        initialized = 1;
    }
    return &factoryMethods[type - 'A'];
}

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Method Usage
    FactoryMethod* factory = getFactoryMethod('A');
    factory->create();

    factory = getFactoryMethod('B');
    factory->create();

    return 0;
}