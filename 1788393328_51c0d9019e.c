#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void*);
} Singleton;

Singleton* Singleton_get_instance() {
    static Singleton instance = {0};
    static int initialized = 0;
    if (!initialized) {
        instance.get_data = &Singleton_get_data;
        initialized = 1;
    }
    return &instance;
}

int Singleton_get_data(void* instance) {
    return ((Singleton*)instance)->data;
}

int main() {
    srand(time(0));
    Singleton* instance = Singleton_get_instance();
    instance->data = rand() % 100;
    printf("Random Number: %d\n", instance->data);
    return 0;
}