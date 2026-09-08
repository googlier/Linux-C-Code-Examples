#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* create_array(int size, int type_size) {
    return malloc(size * type_size);
}

void init_array(void* array, int size, int type_size, int init_value) {
    char* char_array = (char*)array;
    for (int i = 0; i < size * type_size; i++) {
        char_array[i] = init_value;
    }
}

void shuffle_array(void* array, int size, int type_size) {
    char* char_array = (char*)array;
    srand(time(NULL));
    for (int i = size * type_size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = char_array[i];
        char_array[i] = char_array[j];
        char_array[j] = temp;
    }
}

void print_array(void* array, int size, int type_size) {
    char* char_array = (char*)array;
    for (int i = 0; i < size * type_size; i++) {
        printf("%d ", char_array[i]);
    }
    printf("\n");
}

int main() {
    int* array = (int*)create_array(ARRAY_SIZE, sizeof(int));
    init_array(array, ARRAY_SIZE, sizeof(int), 0);
    shuffle_array(array, ARRAY_SIZE, sizeof(int));
    print_array(array, ARRAY_SIZE, sizeof(int));
    free(array);
    return 0;
}