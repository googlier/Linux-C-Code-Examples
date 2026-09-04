#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static void* instances[MAX_INSTANCES];

void* singleton_create(size_t size, void (*init)(void*)) {
    if (instance_count < MAX_INSTANCES) {
        instances[instance_count] = malloc(size);
        init(instances[instance_count]);
        instance_count++;
        return instances[instance_count - 1];
    } else {
        return NULL;
    }
}

void singleton_destroy(void* instance) {
    for (int i = 0; i < instance_count; i++) {
        if (instances[i] == instance) {
            free(instance);
            for (int j = i; j < instance_count - 1; j++) {
                instances[j] = instances[j + 1];
            }
            instance_count--;
            return;
        }
    }
}

// Problem: Generate a random number between 1 and 100 and print it

void init_func(void* instance) {
    *(int*)instance = 0;
}

int main() {
    srand(time(NULL));
    int* random_number = (int*)singleton_create(sizeof(int), init_func);
    if (random_number != NULL) {
        *random_number = rand() % 100 + 1;
        printf("Random Number: %d\n", *random_number);
        singleton_destroy(random_number);
    } else {
        printf("Failed to create instance\n");
    }
    return 0;
}