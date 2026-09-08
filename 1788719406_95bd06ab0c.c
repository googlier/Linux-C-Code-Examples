#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE(type, name) \
static type* name = NULL; \
type* get_##name() { \
    if (name == NULL) { \
        name = (type*)malloc(sizeof(type)); \
        if (name == NULL) { \
            exit(EXIT_FAILURE); \
        } \
        name->init(); \
    } \
    return name; \
}

typedef struct {
    void (*init)(void);
    int (*add)(int, int);
} Calculator;

void Calculator_init(void) {
    // Initialization logic
}

int Calculator_add(int a, int b) {
    return a + b;
}

SINGLETON_INSTANCE(Calculator, calculator)

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    printf("Random numbers: %d, %d\n", a, b);
    int result = get_calculator()->add(a, b);
    printf("Sum: %d\n", result);
    return 0;
}