#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int count;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance(int data) {
    if(instance == NULL) {
        if(MAX_INSTANCE > 0) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = data;
            instance->count = 1;
        }
    } else {
        instance->count++;
    }
    return instance;
}

void freeInstance() {
    if(instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

void printSingletonData() {
    if(instance != NULL) {
        printf("Singleton Data: %d, Count: %d\n", instance->data, instance->count);
    }
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    getInstance(randomData);
    printSingletonData();
    freeInstance();
    return 0;
}