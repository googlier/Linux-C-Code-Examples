#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % ARRAY_SIZE;
        initialized = 1;
    }

    return &instance;
}

// Function to shuffle an array
void shuffle(int arr[], int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int arr[ARRAY_SIZE] = {0};
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = i;
    }

    shuffle(arr, ARRAY_SIZE);

    Singleton* singleton = getInstance();
    printf("Shuffled Array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    printf("Singleton Value: %d\n", singleton->value);

    return 0;
}