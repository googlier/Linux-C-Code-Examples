#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static struct Singleton* instances[MAX_INSTANCES];

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        struct Singleton* instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        instance->data = rand() % 100;
        instances[instance_count++] = instance;
    }
    return instances[0];
}

void freeInstance(struct Singleton* instance) {
    for (int i = 0; i < instance_count; i++) {
        if (instances[i] == instance) {
            free(instances[i]);
            for (; i < instance_count - 1; i++) {
                instances[i] = instances[i + 1];
            }
            instance_count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    struct Singleton* instance = getInstance();
    printf("Random data: %d\n", instance->data);

    freeInstance(instance);
    return 0;
}