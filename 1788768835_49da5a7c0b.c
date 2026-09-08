#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
static int *instance = NULL;

int *getSingleton() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand() % MAX_NUM + 1;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int *number = getSingleton();
    printf("Random Number: %d\n", *number);
    free(instance);
    return 0;
}