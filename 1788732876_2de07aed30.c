#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstCall = 1;
    if (firstCall) {
        instance.value = rand() % 100;
        firstCall = 0;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Random Number: %d\n", instance->value);
    return 0;
}