#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder* instance = NULL;
    if (instance == NULL) {
        instance = (DataHolder*)malloc(sizeof(DataHolder));
        if (instance == NULL) {
            return NULL;
        }
        instance->count = 0;
    }
    return instance;
}

void addData(int value) {
    DataHolder* instance = getInstance();
    if (instance->count < MAX_SIZE) {
        instance->data[instance->count++] = value;
    } else {
        printf("DataHolder is full!\n");
    }
}

int getData(int index) {
    DataHolder* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    } else {
        printf("Invalid index!\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        addData(rand() % 100);
    }

    for (int i = 0; i < 5; i++) {
        printf("Data at index %d: %d\n", i, getData(i));
    }

    return 0;
}