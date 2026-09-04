#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Programming Problem: Implement a function to generate a random number between 1 and 100, store it in a singleton, and return the stored value
int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Random value: %d\n", singleton->value);
    return 0;
}