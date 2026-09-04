#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

void freeInstance() {
    Singleton *instance = getInstance(0);
    free(instance);
}

int main() {
    srand(time(NULL));
    int randomData = rand() % ARRAY_SIZE;
    Singleton *singleton = getInstance(randomData);
    printf("Singleton data: %d\n", singleton->data);
    freeInstance();
    return 0;
}