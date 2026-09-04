#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *instance = NULL;
int *getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    int *num = getInstance();
    printf("Singleton value: %d\n", *num);
    return 0;
}