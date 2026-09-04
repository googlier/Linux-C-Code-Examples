#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DataStruct;

DataStruct* createDataStruct(int size) {
    DataStruct* ds = (DataStruct*)malloc(sizeof(DataStruct));
    ds->size = size;
    for (int i = 0; i < size; i++) {
        ds->data[i] = rand() % 100;
    }
    return ds;
}

void printDataStruct(DataStruct* ds) {
    for (int i = 0; i < ds->size; i++) {
        printf("%d ", ds->data[i]);
    }
    printf("\n");
}

void reverseDataStruct(DataStruct* ds) {
    int start = 0;
    int end = ds->size - 1;
    while (start < end) {
        int temp = ds->data[start];
        ds->data[start] = ds->data[end];
        ds->data[end] = temp;
        start++;
        end--;
    }
}

int main() {
    srand(time(0));
    DataStruct* ds = createDataStruct(ARRAY_SIZE);
    printDataStruct(ds);
    reverseDataStruct(ds);
    printDataStruct(ds);
    free(ds);
    return 0;
}