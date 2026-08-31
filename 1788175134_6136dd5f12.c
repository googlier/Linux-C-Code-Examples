#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} DataHolder;

DataHolder* DataHolder_instance = NULL;

DataHolder* DataHolder_getInstance() {
    if (DataHolder_instance == NULL) {
        DataHolder_instance = (DataHolder*)malloc(sizeof(DataHolder));
        DataHolder_instance->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        DataHolder_instance->size = 0;
    }
    return DataHolder_instance;
}

void DataHolder_add(int value) {
    if (DataHolder_instance->size < ARRAY_SIZE) {
        DataHolder_instance->data[DataHolder_instance->size++] = value;
    }
}

int DataHolder_sum() {
    int sum = 0;
    for (int i = 0; i < DataHolder_instance->size; i++) {
        sum += DataHolder_instance->data[i];
    }
    return sum;
}

int main() {
    srand(time(NULL));
    DataHolder* dh = DataHolder_getInstance();
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        DataHolder_add(rand() % 100);
    }
    
    printf("Sum of array: %d\n", DataHolder_sum());
    
    free(dh->data);
    free(dh);
    
    return 0;
}