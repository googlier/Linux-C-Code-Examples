#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_SINGLETON(class_name) \
    class_name* get_instance() { \
        static class_name instance; \
        return &instance; \
    }

typedef struct {
    int value;
} Singleton;

INSTANCE_SINGLETON(Singleton)

int main() {
    srand(time(NULL));

    Singleton* instance = get_instance();
    instance->value = rand() % 100;

    printf("Singleton Value: %d\n", instance->value);

    return 0;
}