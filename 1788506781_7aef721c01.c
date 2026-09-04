#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*add)(struct Singleton*, int);
    int (*get)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.add = (int (*)(struct Singleton*, int))(&add);
        instance.get = (int (*)(struct Singleton*))(&get);
        initialized = 1;
    }
    return &instance;
}

int add(Singleton* self, int val) {
    self->value += val;
    return self->value;
}

int get(Singleton* self) {
    return self->value;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton* instance = getInstance();
    int result = instance->add(instance, randomValue);

    printf("Added value: %d\n", randomValue);
    printf("New value: %d\n", result);

    return 0;
}