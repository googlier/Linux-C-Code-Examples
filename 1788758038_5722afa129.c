#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* Singleton(void* arg) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = arg;
    }
    return instance;
}

int* GetRandomArray() {
    static int array[ARRAY_SIZE];
    int i;
    srand(time(NULL));
    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void PrintArray(int* array) {
    int i;
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int* array = GetRandomArray();
    PrintArray(array);

    void* singletonInstance = Singleton(array);
    if (singletonInstance == array) {
        printf("Singleton instance is correct.\n");
    } else {
        printf("Singleton instance is incorrect.\n");
    }

    return 0;
}