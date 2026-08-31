#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

// Singleton Pattern End

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    int* count = getInstance();
    (*count)++;

    printf("Random Number: %d\n", random_number);
    printf("Count: %d\n", *count);

    free(instance);

    return 0;
}