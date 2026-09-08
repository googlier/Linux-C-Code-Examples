#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern
typedef struct {
    int *data;
    int count;
} DataHolder;

DataHolder *getInstance() {
    static DataHolder instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int *)malloc(MAX * sizeof(int));
        instance.count = 0;
        srand(time(NULL));
        for (int i = 0; i < MAX; i++) {
            instance.data[i] = rand() % 100;
        }
        initialized = 1;
    }
    return &instance;
}

void printData() {
    DataHolder *holder = getInstance();
    for (int i = 0; i < holder->count; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");
}

int main() {
    printData();
    return 0;
}