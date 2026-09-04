#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, (int (*)(struct Singleton*))0};
    if (instance.data == 0) {
        instance.increment = (int (*)(struct Singleton*))rand;
        srand(time(NULL));
    }
    return &instance;
}

int increment(Singleton* instance) {
    return instance->increment(instance);
}

int main() {
    Singleton* instance = getInstance();
    int result = increment(instance);
    printf("Random Number: %d\n", result);
    return 0;
}