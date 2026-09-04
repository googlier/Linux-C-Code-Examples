#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
static int instanceCount = 0;
static void* instance = NULL;

void* SingletonCreate(void) {
    if (instanceCount < MAX_INSTANCE) {
        instance = malloc(sizeof(int));
        if (instance != NULL) {
            instanceCount++;
            *((int*)instance) = rand() % 100;
        }
    }
    return instance;
}

void SingletonDestroy(void) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instanceCount = 0;
    }
}

// Problem: Generate a random number and print it
int main() {
    srand(time(0));
    void* singleton = SingletonCreate();
    if (singleton != NULL) {
        printf("Random Number: %d\n", *((int*)singleton));
        SingletonDestroy();
    } else {
        printf("Failed to create instance\n");
    }
    return 0;
}