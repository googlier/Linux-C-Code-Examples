#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance(int size) {
    static Singleton *instance = NULL;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(size * sizeof(int));
        instance->size = size;
        for (int i = 0; i < size; i++) {
            instance->data[i] = rand() % 100;
        }
        instance_count++;
    }
    return instance;
}

void displayData(Singleton* instance) {
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;

    Singleton* instance = getInstance(size);
    displayData(instance);

    free(instance->data);
    free(instance);

    return 0;
}