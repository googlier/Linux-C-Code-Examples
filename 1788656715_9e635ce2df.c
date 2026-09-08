#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % ARRAY_SIZE;
        instance->instance = instance;
    }
    return instance;
}

void displayData() {
    Singleton *singleton = getInstance();
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(0));
    displayData();
    return 0;
}