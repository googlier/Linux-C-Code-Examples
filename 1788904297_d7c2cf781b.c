#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* get_instance() {
    if (instance == NULL && instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance_count++;
    }
    return instance;
}

void destroy_instance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(0));

    for (int i = 0; i < 5; i++) {
        Singleton* singleton = get_instance();
        printf("Instance %d value: %d\n", i, singleton->value);
    }

    destroy_instance();

    return 0;
}