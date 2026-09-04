#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstCall = 1;
    if(firstCall) {
        instance.value = rand() % 100;
        firstCall = 0;
    }
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}