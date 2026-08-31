#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_SIZE 10

typedef struct {
    int array[MAX_SIZE];
    int count;
} Singleton;

Singleton* getSingleton() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->count = 0;
    }
    return instance;
}

void addValue(int value) {
    Singleton* instance = getSingleton();
    if (instance->count < MAX_SIZE) {
        instance->array[instance->count] = value;
        instance->count++;
    }
}

int getValue(int index) {
    Singleton* instance = getSingleton();
    if (index >= 0 && index < instance->count) {
        return instance->array[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        addValue(rand() % 100);
    }

    for (int i = 0; i < 10; i++) {
        printf("Value at index %d: %d\n", i, getValue(i));
    }

    return 0;
}