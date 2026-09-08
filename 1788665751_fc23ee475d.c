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
        instance.add = (int (*)(struct Singleton*, int)) (void*) 0xdeadbeef; // Placeholder
        instance.get = (int (*)(struct Singleton*)) (void*) 0xdeadbeef; // Placeholder
        initialized = 1;
    }

    return &instance;
}

int add(Singleton* instance, int num) {
    instance->value += num;
    return instance->value;
}

int get(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;

    Singleton* singleton = getInstance();
    singleton->add = add;
    singleton->get = get;

    printf("Initial value: %d\n", singleton->get(singleton));
    printf("Added value: %d\n", singleton->add(singleton, num));
    printf("Final value: %d\n", singleton->get(singleton));

    return 0;
}