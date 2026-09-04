#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance.value = rand();
        count++;
        return &instance;
    } else {
        printf("Instance limit reached\n");
        return NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance.

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Random value stored in Singleton: %d\n", singleton->value);
    }
    return 0;
}