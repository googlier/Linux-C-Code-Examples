#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static int *data = NULL;

int* get_instance() {
    if (instance_count >= MAX_INSTANCES) {
        fprintf(stderr, "Cannot create more instances\n");
        return NULL;
    }

    if (data == NULL) {
        data = (int*)malloc(sizeof(int));
        if (data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            return NULL;
        }
    }

    instance_count++;
    *data = rand() % 100;
    return data;
}

// Factory Design Pattern
typedef struct {
    int (*create_instance)();
} Factory;

Factory factory = {
    .create_instance = get_instance
};

int main() {
    srand(time(NULL));

    int* instance1 = factory.create_instance();
    if (instance1 != NULL) {
        printf("Instance 1 data: %d\n", *instance1);
    }

    int* instance2 = factory.create_instance();
    if (instance2 != NULL) {
        printf("Instance 2 data: %d\n", *instance2);
    }

    // Clean up
    free(data);

    return 0;
}