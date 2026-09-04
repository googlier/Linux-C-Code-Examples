#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data[MAX_SIZE];
    int count;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder instance;
    instance.count = 0;
    return &instance;
}

void addData(int value) {
    DataHolder* holder = getInstance();
    if (holder->count < MAX_SIZE) {
        holder->data[holder->count++] = value;
    }
}

int getData(int index) {
    DataHolder* holder = getInstance();
    if (index >= 0 && index < holder->count) {
        return holder->data[index];
    }
    return -1;
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    for (int i = 0; i < size; i++) {
        addData(rand());
    }

    printf("Randomly generated array elements: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", getData(i));
    }
    printf("\n");

    return 0;
}