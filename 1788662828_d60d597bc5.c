#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} DataHolder;

DataHolder* getInstance() {
    static DataHolder instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int*)malloc(sizeof(int)*MAX);
        for (int i=0; i<MAX; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = MAX;
        initialized = 1;
    }
    return &instance;
}

void printData() {
    DataHolder* instance = getInstance();
    printf("Data: ");
    for (int i=0; i<instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    printData();
    return 0;
}