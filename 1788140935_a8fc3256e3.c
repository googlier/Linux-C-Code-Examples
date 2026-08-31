```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int generate_random_number() {
    return rand() % 100;
}

void shuffle_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = generate_random_number();
    }

    printf("Original array: ");
    print_array(arr, ARRAY_SIZE);

    shuffle_array(arr, ARRAY_SIZE);

    printf("Shuffled array: ");
    print_array(arr, ARRAY_SIZE);

    return 0;
}
```