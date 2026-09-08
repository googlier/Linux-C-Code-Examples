#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define MAX_INSTANCES 1
static int instance_count = 0;
static void* instance[MAX_INSTANCES] = {NULL};

void* SingletonCreate() {
    if (instance_count >= MAX_INSTANCES) {
        fprintf(stderr, "Singleton instance limit reached\n");
        return NULL;
    }
    if (instance[instance_count] == NULL) {
        instance[instance_count] = malloc(sizeof(int));
        if (instance[instance_count] == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            return NULL;
        }
        *instance[instance_count] = 0;
        instance_count++;
    }
    return instance[instance_count - 1];
}

void SingletonDestroy() {
    if (instance_count > 0) {
        free(instance[instance_count - 1]);
        instance[instance_count - 1] = NULL;
        instance_count--;
    }
}

int SingletonGetData() {
    return *(int*)SingletonCreate();
}

void SingletonSetData(int data) {
    *(int*)SingletonCreate() = data;
}

int main() {
    srand(time(NULL));

    SingletonSetData(rand() % 100);

    printf("Random number: %d\n", SingletonGetData());

    SingletonDestroy();

    return 0;
}