#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static struct {
    int instance;
    int array[ARRAY_SIZE];
} Singleton;

int SingletonGetInstance() {
    if (Singleton.instance == 0) {
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            Singleton.array[i] = rand() % 100;
        }
        Singleton.instance = 1;
    }
    return Singleton.array[rand() % ARRAY_SIZE];
}

// Factory Method Design Pattern
typedef int (*FactoryMethod)();

static FactoryMethod factoryMethod = SingletonGetInstance;

int FactoryCreate() {
    return factoryMethod();
}

int main() {
    for (int i = 0; i < 10; i++) {
        printf("Random Number: %d\n", FactoryCreate());
    }
    return 0;
}