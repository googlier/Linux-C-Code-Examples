#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if(instance == NULL) {
        instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for(int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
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
    int* data = getInstance();
    for(int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
    destroyInstance();
    return 0;
}