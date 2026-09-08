#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass(name, return_type, ...) \
typedef struct { \
    return_type (*__init__) (__VA_ARGS__); \
    return_type (*__instance__); \
} name; \
static name instance = { \
    NULL, \
    NULL \
}; \
static return_type instance_##name(__VA_ARGS__) { \
    if (instance.__instance__ == NULL) { \
        instance.__instance__ = instance.__init__(__VA_ARGS__); \
    } \
    return instance.__instance__; \
} \
name* get_##name(__VA_ARGS__) { \
    return &instance_##name; \
}

SingletonClass(MySingleton, int, int a, int b)

int __init__(int a, int b) {
    return a + b;
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    MySingleton* singleton = get_MySingleton(a, b);
    printf("Result: %d\n", (*singleton->__instance__)());
    return 0;
}