#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Singleton *singleton = getInstance();
    singleton->data = arr[0];

    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] < singleton->data) {
            singleton->data = arr[i];
        }
    }

    printf("Minimum element: %d\n", singleton->data);

    free(singleton);
    return 0;
}