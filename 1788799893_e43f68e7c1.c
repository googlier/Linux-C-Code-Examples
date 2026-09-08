#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Problem: Generate a random number between 0 and 99 and store it in a Singleton instance.
// Then, print the value of the Singleton instance.

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    setData(singleton, rand() % 100);
    printf("Singleton Data: %d\n", getData(singleton));
    return 0;
}