#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Singleton
typedef struct {
    int data[SIZE];
    int count;
} DataStore;

DataStore* getInstance() {
    static DataStore instance;
    return &instance;
}

void initialize() {
    DataStore* ds = getInstance();
    ds->count = 0;
    for (int i = 0; i < SIZE; i++) {
        ds->data[i] = 0;
    }
}

void insert(int value) {
    DataStore* ds = getInstance();
    if (ds->count < SIZE) {
        ds->data[ds->count++] = value;
    } else {
        printf("Store is full!\n");
    }
}

void display() {
    DataStore* ds = getInstance();
    for (int i = 0; i < ds->count; i++) {
        printf("%d ", ds->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    initialize();
    for (int i = 0; i < SIZE; i++) {
        insert(rand() % 100);
    }
    display();
    return 0;
}