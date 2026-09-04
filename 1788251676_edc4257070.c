#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*add)(int, int);
    int (*subtract)(int, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.add = (int (*)(int, int))malloc(sizeof(int (*)(int, int)));
        *instance.add = (int (*)(int, int))(&add);
        instance.subtract = (int (*)(int, int))malloc(sizeof(int (*)(int, int)));
        *instance.subtract = (int (*)(int, int))(&subtract);
        initialized = 1;
    }
    return &instance;
}

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    Singleton* instance = getInstance();
    printf("Adding %d and %d: %d\n", a, b, instance->add(a, b));
    printf("Subtracting %d from %d: %d\n", a, b, instance->subtract(a, b));
    free(instance->add);
    free(instance->subtract);
    return 0;
}