#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} DataStore;

DataStore* createDataStore() {
    DataStore* ds = (DataStore*)malloc(sizeof(DataStore));
    ds->count = 0;
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        ds->data[i] = rand() % 100;
    }
    return ds;
}

void* findOddNumbers(DataStore* ds) {
    int* oddNumbers = (int*)malloc(ARRAY_SIZE * sizeof(int));
    int oddCount = 0;
    for (int i = 0; i < ds->count; i++) {
        if (ds->data[i] % 2 != 0) {
            oddNumbers[oddCount++] = ds->data[i];
        }
    }
    oddNumbers[oddCount] = -1;
    return oddNumbers;
}

int main() {
    DataStore* ds = createDataStore();
    void* oddNumbers = findOddNumbers(ds);
    int* nums = (int*)oddNumbers;
    printf("Odd numbers:\n");
    while (*nums != -1) {
        printf("%d ", *nums);
        nums++;
    }
    free(oddNumbers);
    free(ds);
    return 0;
}