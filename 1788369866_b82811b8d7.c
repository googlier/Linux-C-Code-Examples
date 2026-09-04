#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *singleton_instance = NULL;

Singleton* get_singleton_instance(int size) {
    if (singleton_instance == NULL) {
        if (MAX_INSTANCES > 0) {
            singleton_instance = (Singleton*)malloc(sizeof(Singleton));
            singleton_instance->data = (int*)malloc(size * sizeof(int));
            singleton_instance->size = size;
            for (int i = 0; i < size; i++) {
                singleton_instance->data[i] = rand() % 100;
            }
        } else {
            fprintf(stderr, "Cannot create more than %d instance(s)\n", MAX_INSTANCES);
        }
    }
    return singleton_instance;
}

void destroy_singleton_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance->data);
        free(singleton_instance);
        singleton_instance = NULL;
    }
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    Singleton* instance = get_singleton_instance(size);
    printf("Singleton instance data:\n");
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
    destroy_singleton_instance();
    return 0;
}