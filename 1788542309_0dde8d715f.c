#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton *getInstance(int data) {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instances[count].data = data;
        instances[count].instance = &instances[count];
        count++;
        return instances[0].instance;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    int randomData = rand() % 100;
    Singleton *singletonInstance = getInstance(randomData);

    if (singletonInstance != NULL) {
        printf("Singleton Instance Data: %d\n", singletonInstance->data);
    } else {
        printf("Failed to create Singleton Instance\n");
    }

    return 0;
}