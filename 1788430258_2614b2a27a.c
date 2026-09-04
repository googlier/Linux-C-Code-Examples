#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.instance_count++;
    if (instance.instance_count > MAX_INSTANCE) {
        fprintf(stderr, "Too many instances of Singleton\n");
        exit(1);
    }
    return &instance;
}

void setValue(Singleton* instance, int val) {
    instance->value = val;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    setValue(instance, rand() % 100);

    printf("Random value: %d\n", getValue(instance));

    return 0;
}