#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE ((Singleton*)(&instance))

typedef struct Singleton {
    int data;
    struct Singleton* (*getInstance)();
} Singleton;

Singleton instance = {0, NULL};

Singleton* Singleton_getInstance() {
    if (instance.getInstance == NULL) {
        instance.getInstance = Singleton_getInstance;
        instance.data = rand() % 100;
    }
    return &instance;
}

void printData() {
    Singleton* instance = INSTANCE;
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));
    printData();
    printData();
    return 0;
}