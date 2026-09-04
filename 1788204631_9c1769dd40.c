#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton *instance = NULL;

Singleton* getSingletonInstance(int data) {
    if (instance == NULL && MAX_INSTANCE == 1) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Singleton *singleton = getSingletonInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}