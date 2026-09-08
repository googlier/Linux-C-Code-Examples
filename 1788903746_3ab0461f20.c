#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *instance = NULL;

Singleton* getInstance() {
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCES && instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(10 * sizeof(int));
        instance->size = 10;
        srand(time(NULL));
        for (int i = 0; i < instance->size; i++) {
            instance->data[i] = rand() % 100;
        }
        instance_count++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance->data);
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    Singleton *singleton = getInstance();
    int random_number = singleton->data[rand() % singleton->size];
    printf("Random Number: %d\n", random_number);
    freeInstance();
    return 0;
}