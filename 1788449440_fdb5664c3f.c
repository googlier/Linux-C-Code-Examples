#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton design pattern
typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.size = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        instance.data[i] = rand() % 100;
    }
    return &instance;
}

void displayData(Singleton* instance) {
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    displayData(instance);
    return 0;
}