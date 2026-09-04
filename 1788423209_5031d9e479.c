#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* sharedResource = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int* GetSharedResource() {
    pthread_mutex_lock(&mutex);
    if (sharedResource == NULL) {
        sharedResource = malloc(ARRAY_SIZE * sizeof(int));
        if (sharedResource != NULL) {
            for (int i = 0; i < ARRAY_SIZE; i++) {
                sharedResource[i] = rand() % 100;
            }
        }
    }
    pthread_mutex_unlock(&mutex);
    return sharedResource;
}

void FreeSharedResource() {
    pthread_mutex_lock(&mutex);
    if (sharedResource != NULL) {
        free(sharedResource);
        sharedResource = NULL;
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    srand(time(NULL));

    int* resource = GetSharedResource();
    if (resource != NULL) {
        printf("Resource values: ");
        for (int i = 0; i < ARRAY_SIZE; i++) {
            printf("%d ", resource[i]);
        }
        printf("\n");

        FreeSharedResource();
    }

    return 0;
}