#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count >= MAX_INSTANCES) {
        return NULL;
    }
    instance.instance_count++;
    return &instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    if (instance != NULL) {
        setValue(instance, rand() % 100);
        printf("Value: %d\n", getValue(instance));
    } else {
        printf("Failed to create instance\n");
    }
    return 0;
}