#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance();

Singleton* instance = NULL;
int instanceCount = 0;

Singleton* getInstance() {
    if (instanceCount < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = 0;
            instance->count = 1;
            instanceCount++;
        } else {
            instance->count++;
        }
    }
    return instance;
}

int main() {
    srand(time(NULL));

    // Generate random numbers and use Singleton
    for (int i = 0; i < 5; i++) {
        Singleton* singleton = getInstance();
        singleton->data = rand() % 100;
        printf("Instance count: %d, Data: %d\n", singleton->count, singleton->data);
    }

    return 0;
}