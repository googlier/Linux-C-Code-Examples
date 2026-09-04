#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
    int count;
} Singleton;

Singleton *singletonInstance = NULL;

Singleton* getInstance(int size) {
    if (singletonInstance == NULL) {
        if (MAX_INSTANCES > 0) {
            singletonInstance = (Singleton*)malloc(sizeof(Singleton));
            singletonInstance->data = (int*)malloc(size * sizeof(int));
            singletonInstance->size = size;
            singletonInstance->count = 0;
            srand(time(NULL));
        }
    }
    return singletonInstance;
}

int addData(int value) {
    if (singletonInstance->count < singletonInstance->size) {
        singletonInstance->data[singletonInstance->count++] = value;
        return 1;
    }
    return 0;
}

void printData() {
    for (int i = 0; i < singletonInstance->count; i++) {
        printf("%d ", singletonInstance->data[i]);
    }
    printf("\n");
}

int main() {
    Singleton* instance = getInstance(5);
    addData(rand() % 100);
    addData(rand() % 100);
    printData();
    free(instance->data);
    free(instance);
    return 0;
}