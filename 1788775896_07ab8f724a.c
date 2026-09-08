#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instance == NULL && instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instanceCount++;
    }
    return instance;
}

void displayValue() {
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));
    displayValue();
    displayValue();
    return 0;
}