#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Design Pattern: Singleton
// Ensures a class has only one instance and provides a global point of access to it.

typedef struct {
    int data[MAX_SIZE];
    int size;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder instance;
    return &instance;
}

void addData(int value) {
    DataHolder* holder = getInstance();
    if (holder->size < MAX_SIZE) {
        holder->data[holder->size++] = value;
    }
}

int getData(int index) {
    DataHolder* holder = getInstance();
    if (index >= 0 && index < holder->size) {
        return holder->data[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        addData(rand() % 100);
    }

    for (int i = 0; i < 10; i++) {
        printf("Data at index %d: %d\n", i, getData(i));
    }

    return 0;
}