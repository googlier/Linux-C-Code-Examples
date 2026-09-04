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

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = (int*)malloc(100 * sizeof(int));
            instance->size = 100;
            instance->count = 0;
        }
        instanceCount++;
        return instance;
    } else {
        return NULL;
    }
}

void addData(Singleton* instance, int value) {
    if (instance->count < instance->size) {
        instance->data[instance->count++] = value;
    }
}

void printData(Singleton* instance) {
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    if (instance != NULL) {
        for (int i = 0; i < 15; i++) {
            addData(instance, rand() % 100);
        }
        printData(instance);
    } else {
        printf("Singleton instance limit reached\n");
    }
    return 0;
}