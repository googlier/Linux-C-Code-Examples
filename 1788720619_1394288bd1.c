#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.data = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingletonFactory() {
    printf("Singleton Factory created\n");
}

void createFactory() {
    Factory* factory = malloc(sizeof(Factory));
    factory->create = createSingletonFactory;
    factory->create();
    free(factory);
}

// Problem: Implement a function that generates a random number between 1 and 100 and prints it
int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    printf("Random Number: %d\n", randomNumber);
    return 0;
}