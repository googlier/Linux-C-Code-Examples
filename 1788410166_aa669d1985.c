#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int *data;
    int size;
};

struct Database* getInstance() {
    static struct Database instance;
    if (instance.data == NULL) {
        srand(time(NULL));
        instance.size = rand() % 10 + 1;
        instance.data = (int*)malloc(instance.size * sizeof(int));
        for (int i = 0; i < instance.size; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int*);

void sortAscending(int *arr) {
    int temp;
    for (int i = 0; i < getInstance()->size; i++) {
        for (int j = i + 1; j < getInstance()->size; j++) {
            if (arr[i] > arr[j]) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void sortDescending(int *arr) {
    int temp;
    for (int i = 0; i < getInstance()->size; i++) {
        for (int j = i + 1; j < getInstance()->size; j++) {
            if (arr[i] < arr[j]) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void executeStrategy(Strategy strategy) {
    int *data = getInstance()->data;
    strategy(data);
    for (int i = 0; i < getInstance()->size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

int main() {
    executeStrategy(sortAscending);
    executeStrategy(sortDescending);
    return 0;
}