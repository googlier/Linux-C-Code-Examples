#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass(type) \
typedef struct { \
    type data; \
    int initialized; \
} Singleton; \
Singleton* getSingletonInstance() { \
    static Singleton instance; \
    if (!instance.initialized) { \
        instance.data = 0; \
        instance.initialized = 1; \
    } \
    return &instance; \
}

// Problem: Implement a function to shuffle an array of integers using Fisher-Yates algorithm

SingletonClass(int* array)
Singleton* getInstance() {
    return getSingletonInstance();
}

void shuffleArray(int* array, int size) {
    Singleton* instance = getInstance();
    srand(time(0));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int size = sizeof(arr) / sizeof(arr[0]);
    shuffleArray(arr, size);
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}