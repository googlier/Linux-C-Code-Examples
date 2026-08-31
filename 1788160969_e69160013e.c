#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

void printData() {
    Singleton *instance = getInstance();
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(0));
    printData();
    return 0;
}