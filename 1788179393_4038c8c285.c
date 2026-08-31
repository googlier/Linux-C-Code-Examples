#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

static Singleton *instance = NULL;
static int instance_count = 0;

Singleton* getInstance(int data) {
    if (instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance_count++;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Generate a random number and print it

int main() {
    srand(time(NULL));
    int randomNumber = rand();
    printf("Random Number: %d\n", randomNumber);
    return 0;
}