#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            return NULL;
        }
        instance->data = data;
        instance->instance = NULL;
    }
    return instance;
}

void deleteInstance() {
    Singleton *instance = getInstance(0);
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton *singleton = getInstance(randomData);
    if (singleton != NULL) {
        printf("Singleton Data: %d\n", singleton->data);
    }
    deleteInstance();
    return 0;
}