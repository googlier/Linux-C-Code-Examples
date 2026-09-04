#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    instance.instance = NULL;
    return &instance;
}

void printData(Singleton* instance) {
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printData(instance);
    return 0;
}