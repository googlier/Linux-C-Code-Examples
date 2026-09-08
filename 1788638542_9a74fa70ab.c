#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instances[MAX_INSTANCES] = {NULL};
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instances[count++] = (Singleton*)malloc(sizeof(Singleton));
        instances[count - 1]->data = data;
    }

    return instances[0];
}

void freeInstance(Singleton* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Singleton* instance = getInstance(data);
    printf("Singleton Data: %d\n", instance->data);

    freeInstance(instance);

    return 0;
}