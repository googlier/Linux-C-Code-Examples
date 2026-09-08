#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Design Pattern: Singleton
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} DataStore;

DataStore* getInstance() {
    static DataStore* instance = NULL;
    if (instance == NULL) {
        instance = (DataStore*)malloc(sizeof(DataStore));
        instance->count = 0;
    }
    return instance;
}

void addData(int value) {
    DataStore* store = getInstance();
    if (store->count < ARRAY_SIZE) {
        store->data[store->count++] = value;
    }
}

void printData() {
    DataStore* store = getInstance();
    for (int i = 0; i < store->count; i++) {
        printf("%d ", store->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        addData(rand() % 100);
    }
    printData();
    return 0;
}