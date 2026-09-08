#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* createObject(const char* type) {
    if (strcmp(type, "ARRAY") == 0) {
        return malloc(SIZE * sizeof(int));
    }
    return NULL;
}

void initArray(void* obj, int* values) {
    int* array = (int*)obj;
    for (int i = 0; i < SIZE; i++) {
        array[i] = values[i];
    }
}

void printArray(void* obj) {
    int* array = (int*)obj;
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    int values[SIZE];
    for (int i = 0; i < SIZE; i++) {
        values[i] = rand() % 100;
    }

    void* obj = createObject("ARRAY");
    initArray(obj, values);
    printArray(obj);

    free(obj);

    return 0;
}