#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* get_instance(int data) {
    if (instance_count >= MAX_INSTANCE) {
        return NULL;
    }
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance_count++;
    }
    return instance;
}

void free_instance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton* s = get_instance(data);
    if (s != NULL) {
        printf("Singleton instance created with data: %d\n", s->data);
        free_instance();
        printf("Singleton instance freed\n");
    } else {
        printf("Failed to create Singleton instance\n");
    }
    return 0;
}