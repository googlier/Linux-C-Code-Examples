#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.data == 0) {
        instance.increment = &increment;
    }
    return &instance;
}

int increment(Singleton* instance) {
    instance->data++;
    return instance->data;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();

    for (int i = 0; i < 10; i++) {
        printf("Incremented value: %d\n", singleton->increment(singleton));
    }

    return 0;
}