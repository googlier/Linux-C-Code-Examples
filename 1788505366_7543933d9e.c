#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    setValue(singleton, rand() % 100);
    printf("Singleton value: %d\n", getValue(singleton));
    return 0;
}