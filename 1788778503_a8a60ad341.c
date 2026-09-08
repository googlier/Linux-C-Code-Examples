#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* instance = NULL;
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int*, int);
} Strategy;

int linearSearch(int* arr, int size, int key) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}

int binarySearch(int* arr, int size, int key) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == key) {
            return mid;
        } else if (arr[mid] < key) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

void setStrategy(Strategy* strategy, int (*execute)(int*, int, int)) {
    strategy->execute = execute;
}

int main() {
    srand(time(NULL));
    Strategy searchStrategy;
    setStrategy(&searchStrategy, linearSearch);

    int* array = getInstance();
    int key = array[rand() % ARRAY_SIZE];

    int result = searchStrategy.execute(array, ARRAY_SIZE, key);
    if (result != -1) {
        printf("Element found at index: %d\n", result);
    } else {
        printf("Element not found\n");
    }

    free(array);
    return 0;
}