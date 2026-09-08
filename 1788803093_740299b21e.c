#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static int *sharedResource = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int* getSharedResource() {
    if (sharedResource == NULL) {
        pthread_mutex_lock(&mutex);
        if (sharedResource == NULL) {
            sharedResource = (int*)malloc(ARRAY_SIZE * sizeof(int));
            if (sharedResource != NULL) {
                srand(time(NULL));
                for (int i = 0; i < ARRAY_SIZE; i++) {
                    sharedResource[i] = rand() % 100;
                }
            }
        }
        pthread_mutex_unlock(&mutex);
    }
    return sharedResource;
}

void releaseSharedResource() {
    if (sharedResource != NULL) {
        pthread_mutex_lock(&mutex);
        free(sharedResource);
        sharedResource = NULL;
        pthread_mutex_unlock(&mutex);
    }
}

int main() {
    int *resource = getSharedResource();
    if (resource != NULL) {
        for (int i = 0; i < ARRAY_SIZE; i++) {
            printf("%d ", resource[i]);
        }
        printf("\n");
    } else {
        printf("Failed to allocate shared resource\n");
    }
    releaseSharedResource();
    return 0;
}