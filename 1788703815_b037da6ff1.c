#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instances[count].value = value;
        count++;
    }

    return &instances[0];
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance(rand() % 100);

    printf("Initial Value: %d\n", getValue(instance));

    setValue(instance, rand() % 100);

    printf("Updated Value: %d\n", getValue(instance));

    return 0;
}