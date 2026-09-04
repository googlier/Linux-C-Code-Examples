#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
static int* shared_resource = NULL;

int* getSharedResource() {
    if (shared_resource == NULL) {
        shared_resource = (int*)malloc(sizeof(int));
        if (shared_resource == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        *shared_resource = rand() % 100;
    }
    return shared_resource;
}

// Factory Pattern Implementation
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (factory == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    switch (type) {
        case 1:
            factory->create = getSharedResource;
            break;
        default:
            fprintf(stderr, "Unknown type\n");
            exit(EXIT_FAILURE);
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory(1);
    int* resource = factory->create();
    printf("Resource value: %d\n", *resource);
    free(factory);
    free(resource);
    return 0;
}