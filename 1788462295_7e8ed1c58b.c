#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_NUMBER 100

typedef struct {
    int number;
} NumberHolder;

NumberHolder* getInstance() {
    static NumberHolder instance;
    instance.number = rand() % (MAX_NUMBER + 1);
    return &instance;
}

// Function to find the largest number in an array using Singleton
void findLargest(int arr[], int size) {
    NumberHolder* holder = getInstance();
    int largest = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > largest) {
            largest = arr[i];
        }
    }
    holder->number = largest;
    printf("Largest number: %d\n", holder->number);
}

int main() {
    srand(time(NULL));
    int arr[] = {3, 5, 1, 2, 4, 8, 6, 7, 9, 10};
    int size = sizeof(arr) / sizeof(arr[0]);
    findLargest(arr, size);
    return 0;
}