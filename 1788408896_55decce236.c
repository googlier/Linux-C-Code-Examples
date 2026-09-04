#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
static int *shared_resource = NULL;

int get_shared_resource() {
    if (shared_resource == NULL) {
        shared_resource = (int *)malloc(sizeof(int));
        *shared_resource = rand() % MAX;
    }
    return *shared_resource;
}

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

Factory int_factory = {
    .create = get_shared_resource
};

int main() {
    srand(time(NULL));

    int *num = int_factory.create();

    printf("Random Number: %d\n", *num);

    free(shared_resource);

    return 0;
}