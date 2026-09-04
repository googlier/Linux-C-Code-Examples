#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory pattern implementation
typedef struct {
    void (*create)(void);
} Factory;

void createProductA(void) {
    printf("Product A created\n");
}

void createProductB(void) {
    printf("Product B created\n");
}

Factory* getFactory(char type) {
    static Factory factoryA = {createProductA};
    static Factory factoryB = {createProductB};
    if (type == 'A') return &factoryA;
    if (type == 'B') return &factoryB;
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton pattern usage
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    // Factory pattern usage
    char choice = (rand() % 2 == 0) ? 'A' : 'B';
    Factory* factory = getFactory(choice);
    if (factory) factory->create();

    return 0;
}