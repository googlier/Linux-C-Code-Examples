#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern Implementation
typedef struct {
    int data[SIZE];
    int count;
    int* (*getInstance)();
} Singleton;

Singleton* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->count = 0;
        for (int i = 0; i < SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance->data;
}

int main() {
    srand(time(NULL));
    int* numbers = getInstance();
    printf("Random numbers: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    return 0;
}