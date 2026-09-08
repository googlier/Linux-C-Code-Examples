#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static Singleton* instancePtr = NULL;
    if (instancePtr == NULL) {
        instancePtr = &instance;
        instance.value = rand() % MAX;
    }
    return instancePtr;
}

void printSingletonValue() {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));
    printSingletonValue();
    return 0;
}