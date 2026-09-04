#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static int *shared_resource = NULL;

int* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        if (shared_resource == NULL) {
            shared_resource = (int*)malloc(sizeof(int));
            if (shared_resource == NULL) {
                printf("Memory allocation failed\n");
                return NULL;
            }
            *shared_resource = 0;
        }
        instance_count++;
    }
    return shared_resource;
}

void destroyInstance() {
    if (shared_resource != NULL) {
        free(shared_resource);
        shared_resource = NULL;
    }
    instance_count = 0;
}

// Problem: Generate a random number between 1 and 100 and store it in a shared resource using Singleton Pattern

int main() {
    srand(time(NULL));
    int *shared = getInstance();
    if (shared != NULL) {
        *shared = rand() % 100 + 1;
        printf("Random number stored: %d\n", *shared);
    }
    destroyInstance();
    return 0;
}