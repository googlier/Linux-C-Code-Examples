#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int* getInstance() {
    if(instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand();
    }
    return instance;
}

void destroyInstance() {
    if(instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int* ptr = getInstance();
    printf("Random Number: %d\n", *ptr);
    destroyInstance();
    return 0;
}