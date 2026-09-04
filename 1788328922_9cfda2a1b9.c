#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void* clone(void* obj, size_t size) {
    void* copy = malloc(size);
    if (copy) {
        memcpy(copy, obj, size);
    }
    return copy;
}

void* create(int size) {
    int* arr = malloc(size * sizeof(int));
    if (arr) {
        for (int i = 0; i < size; i++) {
            arr[i] = rand() % 100;
        }
    }
    return arr;
}

void display(void* obj, size_t size) {
    int* arr = (int*)obj;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void* append(void* obj, size_t* size, int value) {
    *size += 1;
    int* new_arr = realloc(obj, *size * sizeof(int));
    if (new_arr) {
        new_arr[*size - 1] = value;
    }
    return new_arr;
}

int main() {
    srand(time(0));
    int size = 5;
    void* original = create(size);
    display(original, size);

    void* clone_obj = clone(original, size * sizeof(int));
    display(clone_obj, size);

    int new_value = rand() % 100;
    original = append(original, &size, new_value);
    display(original, size);

    free(original);
    free(clone_obj);
    return 0;
}