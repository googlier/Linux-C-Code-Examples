#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % (MAX_NUM + 1);
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int* num = getInstance();
    printf("Random Number: %d\n", *num);
    free(instance);
    return 0;
}