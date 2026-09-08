#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
    void (*increment)(void);
} Singleton;

Singleton *instance = NULL;

Singleton* getInstance() {
    if (instance == NULL && instance->count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->count = 0;
        instance->increment = (void (*)(void))increment;
    }
    return instance;
}

void increment() {
    getInstance()->data++;
    getInstance()->count++;
}

int main() {
    srand(time(NULL));

    int randomNum = rand() % 100;

    getInstance()->data = randomNum;

    printf("Initial Value: %d\n", getInstance()->data);

    getInstance()->increment();

    printf("Incremented Value: %d\n", getInstance()->data);

    return 0;
}