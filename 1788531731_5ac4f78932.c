#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int *sharedResource = NULL;

int *getInstance() {
    if (sharedResource == NULL) {
        sharedResource = (int *)malloc(sizeof(int));
        if (sharedResource == NULL) {
            exit(1);
        }
        *sharedResource = 0;
    }
    return sharedResource;
}

// Factory design pattern
typedef struct {
    int (*create)(int);
} Factory;

int createInstance(int value) {
    *getInstance() += value;
    return *getInstance();
}

Factory factory = {createInstance};

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    printf("Random Value: %d\n", randomValue);
    int result = factory.create(randomValue);
    printf("Result: %d\n", result);

    free(sharedResource);
    return 0;
}