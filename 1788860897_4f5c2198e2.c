#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand();
    }
    return instance;
}

void freeInstance() {
    free(instance);
    instance = NULL;
}

// Problem: Generate a random number and ensure it's unique within a session
int generateUniqueRandomNumber(int* numbers, int size) {
    int num;
    do {
        num = rand() % 100; // Generate a random number between 0 and 99
    } while (search(numbers, size, num) != -1); // Check if the number already exists
    return num;
}

int search(int arr[], int n, int x) {
    for (int i = 0; i < n; i++)
        if (arr[i] == x)
            return i;
    return -1;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    int size = 5;
    int* numbers = (int*)malloc(size * sizeof(int));

    for (int i = 0; i < size; i++) {
        numbers[i] = generateUniqueRandomNumber(numbers, i);
        printf("%d ", numbers[i]);
    }

    free(numbers);
    freeInstance();

    return 0;
}