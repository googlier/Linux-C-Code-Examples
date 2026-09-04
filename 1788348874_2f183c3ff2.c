#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void printData(Singleton* instance) {
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    printData(instance);

    return 0;
}