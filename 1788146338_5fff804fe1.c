#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].data = value;
        count++;
    }
    return instances;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* instance = getInstance(randomValue);
    printf("Random value: %d\n", instance->data);
    return 0;
}