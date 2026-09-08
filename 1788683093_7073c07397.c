#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *instance = NULL;
int * getInstance() {
    if(instance == NULL) {
        instance = (int*) malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int *number = getInstance();
    printf("Generated number: %d\n", *number);
    free(instance);
    return 0;
}