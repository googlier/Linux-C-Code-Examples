#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    int size;
} Array;

typedef struct {
    Array* array;
    int position;
} Cursor;

void cursor_init(Cursor* cursor, Array* array) {
    cursor->array = array;
    cursor->position = 0;
}

int cursor_has_next(Cursor* cursor) {
    return cursor->position < cursor->array->size;
}

int cursor_next(Cursor* cursor) {
    if (cursor_has_next(cursor)) {
        return cursor->array->data[cursor->position++];
    }
    return -1; // Error: No more elements
}

void cursor_remove(Cursor* cursor) {
    if (cursor_has_next(cursor)) {
        for (int i = cursor->position; i < cursor->array->size - 1; i++) {
            cursor->array->data[i] = cursor->array->data[i + 1];
        }
        cursor->array->size--;
    }
}

void array_init(Array* array, int size) {
    array->data = (int*)malloc(size * sizeof(int));
    array->size = size;
}

void array_destroy(Array* array) {
    free(array->data);
}

void shuffle(int* array, int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    Array array;
    array_init(&array, 10);
    for (int i = 0; i < array.size; i++) {
        array.data[i] = i + 1;
    }
    shuffle(array.data, array.size);

    Cursor cursor;
    cursor_init(&cursor, &array);

    printf("Original array: ");
    for (int i = 0; i < array.size; i++) {
        printf("%d ", array.data[i]);
    }
    printf("\n");

    printf("Shuffled array: ");
    while (cursor_has_next(&cursor)) {
        printf("%d ", cursor_next(&cursor));
    }
    printf("\n");

    cursor_init(&cursor, &array);
    cursor_next(&cursor);
    cursor_remove(&cursor);

    printf("Array after removing the first element: ");
    while (cursor_has_next(&cursor)) {
        printf("%d ", cursor_next(&cursor));
    }
    printf("\n");

    array_destroy(&array);

    return 0;
}