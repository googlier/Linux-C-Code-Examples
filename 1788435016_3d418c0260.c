#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

void displayData(Singleton *singleton) {
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    Singleton *singleton = getInstance(randomData);
    displayData(singleton);

    return 0;
}