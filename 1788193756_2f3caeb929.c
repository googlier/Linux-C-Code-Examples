#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance[MAX_INSTANCES] = { NULL };
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance[instanceCount] = (Singleton*)malloc(sizeof(Singleton));
        instance[instanceCount]->data = (int*)malloc(sizeof(int) * 10);
        instance[instanceCount]->size = 10;
        instance[instanceCount]->count = 0;
        instanceCount++;
    }

    return instance[0];
}

// Problem: Generate and display a random number between 1 and 100

int main() {
    srand(time(NULL));
    int randomNumber = getInstance()->data[getInstance()->count++] % 100 + 1;

    printf("Random Number: %d\n", randomNumber);

    return 0;
}