#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX;
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random value: %d\n", singleton->value);
    return 0;
}