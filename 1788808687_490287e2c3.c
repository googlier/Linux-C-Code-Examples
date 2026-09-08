#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* get_singleton_instance() {
    static Singleton* instance = NULL;
    static int initialized = 0;

    if (!initialized) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance_count = 0;
        initialized = 1;
    }

    instance->instance_count++;
    if (instance->instance_count > MAX_INSTANCE) {
        printf("Cannot create more than one instance\n");
        return NULL;
    }

    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* s1 = get_singleton_instance();
    Singleton* s2 = get_singleton_instance();

    if (s1 == s2) {
        printf("Both instances are the same\n");
    } else {
        printf("Instances are different\n");
    }

    printf("Data in singleton instance: %d\n", s1->data);

    return 0;
}