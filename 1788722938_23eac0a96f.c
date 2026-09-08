#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->count = 0;
    }
    return instance;
}

void SingletonAddData(int value) {
    Singleton* instance = SingletonGetInstance();
    if (instance->count < ARRAY_SIZE) {
        instance->data[instance->count++] = value;
    }
}

void SingletonDisplayData() {
    Singleton* instance = SingletonGetInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        SingletonAddData(rand() % 100);
    }
    SingletonDisplayData();
    return 0;
}