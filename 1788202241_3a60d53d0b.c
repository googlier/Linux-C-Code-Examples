#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

#define MAX 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int init = 0;
    if (!init) {
        srand(time(NULL));
        instance.value = rand() % MAX;
        init = 1;
    }
    return &instance;
}

// Problem: Generate a random number between 1 and 100 and ensure it's unique for each program run

int main() {
    Singleton* singleton = getInstance();
    printf("Random number: %d\n", singleton->value);
    return 0;
}