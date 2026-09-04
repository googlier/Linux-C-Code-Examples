#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int *instance = NULL;

int *GetInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

void ReleaseInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int *value = GetInstance();
    printf("Random Value: %d\n", *value);
    ReleaseInstance();
    return 0;
}