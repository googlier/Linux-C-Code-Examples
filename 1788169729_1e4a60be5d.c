#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Strategy
typedef struct Strategy {
    int (*execute)(int[], int);
} Strategy;

int linearSearch(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

int binarySearch(int arr[], int size, int target) {
    int low = 0, high = size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

void setStrategy(Strategy *s, int (*func)(int[], int, int)) {
    s->execute = func;
}

int main() {
    srand(time(NULL));
    int arr[SIZE], target;
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
    target = rand() % 100;

    Strategy s;
    if (target < 50) {
        setStrategy(&s, linearSearch);
    } else {
        setStrategy(&s, binarySearch);
    }

    int result = s.execute(arr, SIZE, target);
    if (result != -1) {
        printf("Element found at index: %d\n", result);
    } else {
        printf("Element not found\n");
    }

    return 0;
}