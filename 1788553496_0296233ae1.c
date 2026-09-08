#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void shuffle(int array[], size_t n) {
    srand(time(NULL));
    for(size_t i = n - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int linear_search(int array[], int n, int key) {
    for(int i = 0; i < n; i++) {
        if(array[i] == key) {
            return i;
        }
    }
    return -1;
}

int main() {
    int array[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    shuffle(array, SIZE);
    int key = 5;
    int index = linear_search(array, SIZE, key);
    if(index != -1) {
        printf("Element found at index %d\n", index);
    } else {
        printf("Element not found\n");
    }
    return 0;
}