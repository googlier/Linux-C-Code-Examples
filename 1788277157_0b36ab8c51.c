#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int init = 0;
    if (init == 0) {
        instance.value = 0;
        instance.increment = &increment;
        init = 1;
    }
    return &instance;
}

int increment(Singleton* s) {
    s->value++;
    return s->value;
}

int main() {
    srand(time(0));
    int n = rand() % 10;
    Singleton* instance = getInstance();
    for (int i = 0; i < n; i++) {
        printf("Incremented value: %d\n", instance->increment(instance));
    }
    return 0;
}