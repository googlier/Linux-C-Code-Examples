#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getValue)();
    void (*setValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL, NULL};
    if (instance.getValue == NULL) {
        instance.getValue = &getValue;
        instance.setValue = &setValue;
    }
    return &instance;
}

int getValue() {
    return getInstance()->value;
}

void setValue(int value) {
    getInstance()->value = value;
}

// Problem: Implement a function to shuffle an array using the Fisher-Yates (aka Knuth) shuffle algorithm.

void shuffle(int *array, size_t n) {
    srand(time(NULL));
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    int array[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    size_t n = sizeof(array) / sizeof(array[0]);

    shuffle(array, n);

    for (size_t i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}