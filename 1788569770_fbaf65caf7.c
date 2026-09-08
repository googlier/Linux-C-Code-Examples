#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));

    int *num1 = getInstance();
    int *num2 = getInstance();

    printf("Number 1: %d\n", *num1);
    printf("Number 2: %d\n", *num2);

    return 0;
}