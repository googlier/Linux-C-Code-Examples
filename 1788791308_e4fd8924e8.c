#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instances = 0;

Singleton* getInstance() {
    if (instance == NULL && instances < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
            instances++;
        }
    }
    return instance;
}

// Problem: Implement a function that generates a random number between 1 and 100 and uses the Singleton design pattern to ensure that only one instance of the number generator exists.

int main() {
    srand(time(NULL));

    Singleton* generator = getInstance();
    if (generator != NULL) {
        printf("Random Number: %d\n", generator->data);
    } else {
        printf("Failed to get instance\n");
    }

    return 0;
}