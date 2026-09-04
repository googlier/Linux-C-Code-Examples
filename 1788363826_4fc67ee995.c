#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *array;
    int size;
} DataStructure;

DataStructure* createDataStructure(int size) {
    DataStructure *ds = (DataStructure*)malloc(sizeof(DataStructure));
    ds->array = (int*)malloc(size * sizeof(int));
    ds->size = size;
    return ds;
}

void fillDataStructure(DataStructure *ds) {
    for (int i = 0; i < ds->size; i++) {
        ds->array[i] = rand() % MAX_NUM;
    }
}

void printDataStructure(DataStructure *ds) {
    for (int i = 0; i < ds->size; i++) {
        printf("%d ", ds->array[i]);
    }
    printf("\n");
}

void destroyDataStructure(DataStructure *ds) {
    free(ds->array);
    free(ds);
}

void bubbleSort(int *array, int size) {
    for (int i = 0; i < size-1; i++) {
        for (int j = 0; j < size-i-1; j++) {
            if (array[j] > array[j+1]) {
                int temp = array[j];
                array[j] = array[j+1];
                array[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    DataStructure *ds = createDataStructure(10);
    fillDataStructure(ds);
    printf("Original array: ");
    printDataStructure(ds);
    bubbleSort(ds->array, ds->size);
    printf("Sorted array: ");
    printDataStructure(ds);
    destroyDataStructure(ds);
    return 0;
}