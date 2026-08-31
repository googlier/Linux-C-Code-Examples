#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
        instanceCount++;
    }

    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Data: %d\n", instance->data);

    return 0;
}