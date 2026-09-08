#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
    int (*add)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = ARRAY_SIZE;
        instance.add = NULL;
        initialized = 1;
    }
    return &instance;
}

int addValue(Singleton* instance, int value) {
    if (instance->count < ARRAY_SIZE) {
        instance->data[instance->count++] = value;
        return 0;
    }
    return -1;
}

int main() {
    Singleton* instance = getInstance();
    instance->add = addValue;
    instance->add(instance, 42);
    printf("Added value: %d\n", instance->data[ARRAY_SIZE - 1]);
    return 0;
}