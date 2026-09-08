#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int count;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder *instance = NULL;
    if (instance == NULL) {
        instance = (DataHolder*) malloc(sizeof(DataHolder));
        instance->data = (int*) malloc(SIZE * sizeof(int));
        instance->count = 0;
    }
    return instance;
}

void addData(int value) {
    DataHolder *holder = getInstance();
    if (holder->count < SIZE) {
        holder->data[holder->count++] = value;
    }
}

void printData() {
    DataHolder *holder = getInstance();
    for (int i = 0; i < holder->count; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        addData(rand() % 100);
    }
    printData();
    return 0;
}