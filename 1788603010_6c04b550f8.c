#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_VALUE 100

// Singleton structure
typedef struct {
    int value;
} Singleton;

// Function to get the instance of the Singleton
Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX_VALUE;
    return &instance;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Random Value: %d\n", singleton->value);

    return 0;
}