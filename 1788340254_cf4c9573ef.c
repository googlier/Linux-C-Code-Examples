#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* singleton_instance = NULL;

void* singleton() {
    if (singleton_instance == NULL) {
        singleton_instance = malloc(sizeof(int));
        *(int*)singleton_instance = 0;
    }
    return singleton_instance;
}

void increment_singleton() {
    (*(int*)singleton())++;
}

int get_singleton_value() {
    return *(int*)singleton();
}

int main() {
    srand(time(NULL));

    int* arr = (int*)malloc(ARRAY_SIZE * sizeof(int));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    int min = arr[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    printf("Minimum value: %d\n", min);

    free(arr);

    increment_singleton();
    printf("Singleton value: %d\n", get_singleton_value());

    free(singleton_instance);

    return 0;
}