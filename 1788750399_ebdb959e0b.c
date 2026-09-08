#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCE 1
static struct Singleton {
    int data;
    int instance_count;
} *singleton_instance = NULL;

struct Singleton* get_singleton_instance(int value) {
    if (singleton_instance == NULL && singleton_instance->instance_count < MAX_INSTANCE) {
        singleton_instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singleton_instance->data = value;
        singleton_instance->instance_count = 1;
    } else if (singleton_instance != NULL && singleton_instance->instance_count < MAX_INSTANCE) {
        singleton_instance->data = value;
        singleton_instance->instance_count++;
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;

    struct Singleton* instance = get_singleton_instance(random_value);
    printf("Singleton Data: %d\n", instance->data);

    return 0;
}