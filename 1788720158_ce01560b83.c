#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int ref_count;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->ref_count = 0;
    }
    instance->ref_count++;
    return instance;
}

void releaseInstance() {
    Singleton* instance = getInstance();
    instance->ref_count--;
    if (instance->ref_count == 0) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and check if it's even or odd

int main() {
    srand(time(NULL));
    int number = rand() % 100 + 1;
    Singleton* instance = getInstance();
    instance->data = number;

    if (number % 2 == 0) {
        printf("Number %d is even\n", instance->data);
    } else {
        printf("Number %d is odd\n", instance->data);
    }

    releaseInstance();
    return 0;
}