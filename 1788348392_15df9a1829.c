#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;

    if (firstTime) {
        instance.value = rand() % 100;
        instance.count = 0;
        firstTime = 0;
    }

    instance.count++;
    return &instance;
}

void displayInstanceInfo() {
    Singleton* instance = getInstance();
    printf("Value: %d, Count: %d\n", instance->value, instance->count);
}

int main() {
    srand(time(NULL));
    displayInstanceInfo();
    displayInstanceInfo();
    return 0;
}