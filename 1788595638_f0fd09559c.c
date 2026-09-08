#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int* create_array() {
    int* array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void print_array(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void* binary_search(void* arg) {
    int* data = (int*)arg;
    int key = data[0];
    int* array = (int*)data[1];
    int low = 0;
    int high = ARRAY_SIZE - 1;
    int mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (array[mid] == key) {
            return (void*)(mid + 1);
        } else if (array[mid] < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return NULL;
}

int main() {
    int* array = create_array();
    print_array(array);

    int key;
    printf("Enter a key to search: ");
    scanf("%d", &key);

    int* data = (int*)malloc(sizeof(int) * 2);
    data[0] = key;
    data[1] = array;

    void* result = binary_search((void*)data);
    if (result != NULL) {
        printf("Key found at index: %d\n", *(int*)result);
    } else {
        printf("Key not found\n");
    }

    free(array);
    free(data);

    return 0;
}