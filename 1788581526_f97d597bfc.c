#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define INSTANCE_NAME SingletonInstance

typedef struct {
    int value;
} INSTANCE_NAME;

INSTANCE_NAME* get_instance() {
    static INSTANCE_NAME instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

void print_value() {
    INSTANCE_NAME* instance = get_instance();
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));
    print_value();
    return 0;
}