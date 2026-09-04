#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_INSTANCES 1
#define GET_INSTANCE() (instance == NULL) ? ((instance = (Instance*)malloc(sizeof(Instance))) != NULL) : instance

typedef struct Instance {
    int data;
} Instance;

Instance* instance = NULL;

int main() {
    srand(time(NULL));

    int* numPtr = (int*)malloc(sizeof(int));
    *numPtr = rand() % 100;

    if (GET_INSTANCE()) {
        instance->data = *numPtr;
        printf("Singleton instance data: %d\n", instance->data);
    } else {
        printf("Failed to create singleton instance\n");
    }

    free(numPtr);
    return 0;
}