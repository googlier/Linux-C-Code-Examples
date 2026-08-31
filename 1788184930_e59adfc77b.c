#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instances[MAX_INSTANCES] = {{0, NULL}};
    if (instances[0].instance == NULL) {
        instances[0].data = data;
        instances[0].instance = instances;
    }
    return instances;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton* instance = getInstance(randomData);
    printf("Random Data: %d\n", instance->data);
    return 0;
}