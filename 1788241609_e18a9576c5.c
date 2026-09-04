#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].value = value;
        count++;
        return instances;
    }
    return NULL;
}

void setValue(Singleton* instance, int value) {
    if (instance != NULL) {
        instance->value = value;
    }
}

int getValue(Singleton* instance) {
    if (instance != NULL) {
        return instance->value;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* instance = getInstance(randomValue);
    if (instance != NULL) {
        setValue(instance, 42);
        printf("Value: %d\n", getValue(instance));
    } else {
        printf("Failed to create instance\n");
    }
    return 0;
}