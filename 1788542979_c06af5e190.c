#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingletonInstance(int data) {
    if (instance == NULL && instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance_count++;
    }
    return instance;
}

void freeSingletonInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Implement a function that generates a random number between 1 and 100, then uses a singleton to store and return it. Ensure only one instance of the number is stored.

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    Singleton* singleton = getSingletonInstance(randomNumber);

    printf("Generated random number: %d\n", singleton->data);

    freeSingletonInstance();
    return 0;
}