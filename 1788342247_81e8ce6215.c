#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand();
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int* uniqueValue = getInstance();
    printf("Unique Value: %d\n", *uniqueValue);
    return 0;
}