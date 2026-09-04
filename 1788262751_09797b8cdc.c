#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// SingletonInstance
static int *instance = NULL;

// SingletonCreate
int* SingletonCreate() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// SingletonDestroy
void SingletonDestroy() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    
    int* value1 = SingletonCreate();
    int* value2 = SingletonCreate();

    printf("Value1: %d\n", *value1);
    printf("Value2: %d\n", *value2);

    SingletonDestroy();

    return 0;
}