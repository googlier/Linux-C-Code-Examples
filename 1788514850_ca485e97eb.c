#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
    int (*generate_value)();
} Singleton;

Singleton* get_singleton() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        instance.generate_value = NULL;
        initialized = 1;
    }
    return &instance;
}

int generate_value() {
    return rand() % 100;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = get_singleton();
    if (!singleton->generate_value) {
        singleton->generate_value = generate_value;
    }
    printf("Random Value: %d\n", singleton->generate_value());
    return 0;
}