#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    int randomData = rand() % MAX;

    Singleton *singleton = getInstance(randomData);

    printf("Singleton data: %d\n", singleton->data);

    return 0;
}