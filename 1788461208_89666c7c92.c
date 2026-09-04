#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation

#define MAX_SIZE 10

typedef struct {
    int data[MAX_SIZE];
    int count;
} DataContainer;

DataContainer* DataContainerInstance = NULL;

DataContainer* getInstance() {
    if (DataContainerInstance == NULL) {
        DataContainerInstance = (DataContainer*)malloc(sizeof(DataContainer));
        if (DataContainerInstance != NULL) {
            DataContainerInstance->count = 0;
        }
    }
    return DataContainerInstance;
}

void insertData(int value) {
    DataContainer* instance = getInstance();
    if (instance->count < MAX_SIZE) {
        instance->data[instance->count++] = value;
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < 20; i++) {
        insertData(rand() % 100);
    }

    DataContainer* instance = getInstance();
    printf("Data Container Size: %d\n", instance->count);
    printf("Data Container Data:\n");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");

    return 0;
}