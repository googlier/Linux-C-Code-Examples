#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int count = 0;

    if (instance == NULL && count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        count++;
    }

    return instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton object

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random number in Singleton: %d\n", singleton->data);
    return 0;
}