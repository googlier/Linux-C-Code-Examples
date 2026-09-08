#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    int* value1 = getInstance();
    printf("Value from instance 1: %d\n", *value1);

    int* value2 = getInstance();
    printf("Value from instance 2: %d\n", *value2);

    if (value1 == value2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Instances are different.\n");
    }

    if (*value1 == *value2) {
        printf("Values are the same.\n");
    } else {
        printf("Values are different.\n");
    }

    free(instance);
    return 0;
}