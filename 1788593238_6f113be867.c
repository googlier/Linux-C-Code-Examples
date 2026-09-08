#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

static int instance_count = 0;
static int* instance = NULL;

int* get_instance() {
    if (instance_count < MAX_INSTANCE) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
        instance_count++;
    }
    return instance;
}

void release_instance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count--;
    }
}

int main() {
    srand(time(NULL));
    int* instance1 = get_instance();
    printf("Instance 1 Value: %d\n", *instance1);
    release_instance();

    int* instance2 = get_instance();
    printf("Instance 2 Value: %d\n", *instance2);

    release_instance();

    return 0;
}