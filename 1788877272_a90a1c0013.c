#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % MAX;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Factory Design Pattern
int createRandomNumber() {
    return rand() % MAX;
}

// Bridge Design Pattern
typedef void (*NumberGenerator)(int*);

void displayNumber(int* number) {
    printf("Random Number: %d\n", *number);
}

// Strategy Design Pattern
void sortNumbers(int* arr, int n, void (*sortFunction)(int*, int)) {
    sortFunction(arr, n);
}

void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    
    // Using Singleton
    int* number = getInstance();
    printf("Singleton Number: %d\n", *number);
    freeInstance();

    // Using Factory
    int randomNumber = createRandomNumber();
    printf("Factory Number: %d\n", randomNumber);

    // Using Bridge
    NumberGenerator generator = getInstance;
    displayNumber(generator());

    // Using Strategy
    int arr[] = {34, 7, 23, 32, 5, 62};
    int n = sizeof(arr)/sizeof(arr[0]);
    sortNumbers(arr, n, bubbleSort);
    printf("Sorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}