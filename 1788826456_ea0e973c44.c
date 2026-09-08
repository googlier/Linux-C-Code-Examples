#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5
typedef struct Singleton {
    int value;
    int count;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->count = 0;
    }
    instance->count++;
    return instance;
}

void releaseInstance() {
    if (instance != NULL) {
        instance->count--;
        if (instance->count == 0) {
            free(instance);
            instance = NULL;
        }
    }
}

// Problem: Generate a random number and display it only once per second

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        Singleton* singleton = getInstance();
        printf("Random Number: %d\n", singleton->value);
        releaseInstance();
        sleep(1);
    }
    return 0;
}