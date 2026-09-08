#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data[MAX_SIZE];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.size == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = MAX_SIZE;
    }
    return &instance;
}

void printData(Singleton* instance) {
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    Singleton* instance = getInstance();
    printData(instance);
    return 0;
}