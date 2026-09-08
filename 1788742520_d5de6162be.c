#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Random Data: %d\n", instance->data);
    return 0;
}