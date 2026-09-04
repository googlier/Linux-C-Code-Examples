#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance(int data) {
    if (singleton_instance == NULL && MAX_INSTANCE > 0) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->data = data;
        MAX_INSTANCE--;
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
    int data = rand() % 100;

    Singleton* instance = get_singleton_instance(data);
    printf("Data in Singleton instance: %d\n", instance->data);

    free_singleton_instance();

    return 0;
}