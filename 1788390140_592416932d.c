#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % MAX_VALUE;
        instance->instance = instance;
    }
    return instance;
}

void printData() {
    Singleton* instance = getInstance();
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(0));
    printData();
    return 0;
}