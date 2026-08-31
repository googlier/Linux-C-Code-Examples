#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

void displayData(Singleton* instance) {
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton* singletonInstance = getInstance(randomData);
    displayData(singletonInstance);
    return 0;
}