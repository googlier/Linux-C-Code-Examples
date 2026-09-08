#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern
typedef struct {
    int data[SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void initializeData(Singleton* instance) {
    srand(time(NULL));
    instance->count = 0;
    for(int i = 0; i < SIZE; i++) {
        instance->data[i] = rand() % 100;
        instance->count++;
    }
}

void printData(Singleton* instance) {
    printf("Data: ");
    for(int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    Singleton* instance = getInstance();
    initializeData(instance);
    printData(instance);
    return 0;
}