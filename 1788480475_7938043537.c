#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance.count = 0;
        instanceCount++;
        return &instance;
    }
    return NULL;
}

void addData(Singleton* instance, int value) {
    if (instance->count < MAX_SIZE) {
        instance->data[instance->count++] = value;
    }
}

void displayData(Singleton* instance) {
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
        displayData(instance);
    } else {
        printf("Too many instances created\n");
    }
    return 0;
}