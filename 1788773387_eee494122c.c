#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.value == 0) {
        instance.increment = &increment;
    }
    return &instance;
}

int increment(Singleton* instance) {
    instance->value++;
    return instance->value;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    for (int i = 0; i < 5; i++) {
        printf("Incremented Value: %d\n", instance->increment(instance));
    }
    return 0;
}