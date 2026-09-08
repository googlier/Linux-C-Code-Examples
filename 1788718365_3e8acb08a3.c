#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].value = rand() % 100;
        count++;
    }
    return &instances[0];
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Random Value from Singleton: %d\n", instance->value);
    return 0;
}