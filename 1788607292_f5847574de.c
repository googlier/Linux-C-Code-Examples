#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define INSTANCE_ID 0

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instances[instance_count].value = rand();
        instance_count++;
    }

    return &instances[INSTANCE_ID];
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(0));

    Singleton* instance1 = getInstance();
    setValue(instance1, 42);

    Singleton* instance2 = getInstance();
    printf("Value: %d\n", getValue(instance2));

    return 0;
}