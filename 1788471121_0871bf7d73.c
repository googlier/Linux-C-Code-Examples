#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX 100
#define MIN 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.value == 0) {
        instance.value = rand() % (MAX - MIN + 1) + MIN;
    }
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->value);
    return 0;
}