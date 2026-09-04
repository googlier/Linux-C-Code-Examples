#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_VALUE 100

int* getInstance() {
    static int* instance = NULL;
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % (MAX_VALUE + 1);
    }
    return instance;
}

int getValue() {
    return *getInstance();
}

int main() {
    srand(time(NULL));
    int value = getValue();
    printf("Random Value: %d\n", value);
    return 0;
}