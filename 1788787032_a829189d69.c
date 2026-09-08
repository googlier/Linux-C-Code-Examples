#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int* data;
    int length;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(SIZE * sizeof(int));
        instance->length = SIZE;
        instance->count = 0;
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

int main() {
    Singleton* instance = getInstance();
    int sum = 0;
    for (int i = 0; i < instance->length; i++) {
        sum += instance->data[i];
    }
    printf("Sum: %d\n", sum);
    return 0;
}