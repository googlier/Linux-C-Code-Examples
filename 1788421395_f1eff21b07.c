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

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}