#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
int instance_count = 0;

typedef struct Singleton {
    int data;
} Singleton;

Singleton* get_instance() {
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        return instance;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    Singleton* instance = get_instance();
    if (instance != NULL) {
        printf("Singleton Data: %d\n", instance->data);
        free(instance);
    } else {
        printf("Failed to create Singleton instance\n");
    }
    return 0;
}