#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        if (MAX_INSTANCES > 0) {
            singleton_instance = (Singleton*)malloc(sizeof(Singleton));
            if (singleton_instance == NULL) {
                printf("Memory allocation failed\n");
                exit(1);
            }
            singleton_instance->instance_count = 1;
            singleton_instance->value = rand() % 100;
        } else {
            printf("Singleton instance limit reached\n");
            exit(1);
        }
    }
    return singleton_instance;
}

void free_singleton_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    Singleton* instance = get_singleton_instance();
    printf("Singleton value: %d\n", instance->value);
    free_singleton_instance();
    return 0;
}