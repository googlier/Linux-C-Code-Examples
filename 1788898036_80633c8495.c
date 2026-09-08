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
    printf("Product A created\n");
}

void createProductB(void) {
    printf("Product B created\n");
}

Factory products[] = {
    {createProductA},
    {createProductB}
};

int main() {
    srand(time(0));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    int choice = rand() % 2;
    products[choice].create();

    return 0;
}