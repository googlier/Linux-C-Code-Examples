#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)(void);
    void (*set_value)(int);
} Singleton;

Singleton* get_singleton_instance(void) {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        instance.get_value = &instance.value;
        instance.set_value = (void (*)(int))(&instance.value = (int (*)(int))(&instance.value));
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = get_singleton_instance();
    printf("Initial Value: %d\n", singleton->get_value());
    singleton->set_value(rand() % 100);
    printf("New Value: %d\n", singleton->get_value());
    return 0;
}