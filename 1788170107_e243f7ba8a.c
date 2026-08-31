#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
    int *array;
} Context;

void* Singleton(const char* key, int (*creator)(void)) {
    static Context *instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(Context));
        instance->value = 0;
        instance->array = malloc(MAX_SIZE * sizeof(int));
        instance->value = creator();
    }
    return instance;
}

int createInstance() {
    srand(time(NULL));
    int sum = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        instance->array[i] = rand() % 100;
        sum += instance->array[i];
    }
    return sum;
}

int main() {
    int *result = Singleton("SingletonInstance", createInstance);
    printf("Sum of array elements: %d\n", *result);
    free(result->array);
    free(result);
    return 0;
}