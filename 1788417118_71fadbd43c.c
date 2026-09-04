#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static struct Singleton *instance = NULL;
struct Singleton {
    int data;
    struct Singleton *instance;
};

struct Singleton* getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void bubbleSort(int* arr) {
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void selectionSort(int* arr) {
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

void sortArray(int* arr, Strategy* strategy) {
    strategy->execute(arr);
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    struct Singleton* singletonInstance = getInstance(42);
    printf("Singleton data: %d\n", singletonInstance->data);

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (rand() % 2 == 0) {
        strategy->execute = bubbleSort;
    } else {
        strategy->execute = selectionSort;
    }

    printf("Array before sorting:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    sortArray(arr, strategy);

    printf("Array after sorting:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(strategy);
    free(singletonInstance);

    return 0;
}