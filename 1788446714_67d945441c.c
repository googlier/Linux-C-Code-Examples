#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(MAX_INSTANCES * sizeof(int));
        instance->size = MAX_INSTANCES;
        instance->count = 0;
    }
    return instance;
}

void addValue(int value) {
    Singleton *instance = getInstance();
    if (instance->count < instance->size) {
        instance->data[instance->count++] = value;
    }
}

void printValues() {
    Singleton *instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    for (int i = 0; i < 5; i++) {
        addValue(rand() % 100);
    }
    printValues();
    return 0;
}