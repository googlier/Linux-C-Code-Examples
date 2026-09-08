#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance()
typedef struct Singleton {
    static Singleton* instance;
    int data;
    Singleton(int value) : data(value) {}
} Singleton;

Singleton* Singleton::instance = NULL;

INSTANCE {
    if (instance == NULL) {
        instance = new Singleton(rand() % 100);
    }
    return instance;
}

int main() {
    srand(time(NULL));
    INSTANCE;
    printf("Random Number: %d\n", instance->data);
    return 0;
}