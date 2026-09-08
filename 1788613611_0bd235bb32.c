#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Problem: Generate a random number and print it

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    printf("Random number: %d\n", randomNumber);
    return 0;
}