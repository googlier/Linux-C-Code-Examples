#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*add)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.add = NULL;
        initialized = 1;
    }
    return &instance;
}

int addData(Singleton* instance, int value) {
    instance->data += value;
    return instance->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = getInstance();
    singleton->add = addData;

    int result = singleton->add(singleton, randomValue);
    printf("Added %d to data: %d\n", randomValue, result);

    return 0;
}