#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Design Pattern: Singleton
static struct Singleton {
    int value;
    struct Singleton* instance;
} singleton_instance;

struct Singleton* getInstance() {
    if (singleton_instance.instance == NULL) {
        singleton_instance.instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (singleton_instance.instance != NULL) {
            singleton_instance.value = rand() % 100;
        }
    }
    return singleton_instance.instance;
}

// Function to generate random numbers and store in array
void generateRandomNumbers(int* array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

// Function to find the maximum value in the array
int findMax(int* array, int size) {
    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));

    int randomArray[ARRAY_SIZE];
    generateRandomNumbers(randomArray, ARRAY_SIZE);

    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int max = findMax(randomArray, ARRAY_SIZE);
    printf("Max Value in Array: %d\n", max);

    return 0;
}