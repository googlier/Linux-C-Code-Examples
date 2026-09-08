#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % (MAX_VALUE + 1);
    return &instance;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->value);

    return 0;
}