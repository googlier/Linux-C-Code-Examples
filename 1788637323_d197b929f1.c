#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    char *data;
    int size;
} DynamicArray;

DynamicArray *create_array() {
    DynamicArray *arr = (DynamicArray *)malloc(sizeof(DynamicArray));
    arr->data = (char *)malloc(MAX_LEN * sizeof(char));
    arr->size = 0;
    return arr;
}

void add_element(DynamicArray *arr, char *element) {
    if (arr->size + strlen(element) + 1 > MAX_LEN) {
        printf("Array overflow!\n");
        return;
    }
    strcpy(arr->data + arr->size, element);
    arr->size += strlen(element) + 1;
}

void display_array(DynamicArray *arr) {
    printf("Array contents: %s\n", arr->data);
}

void free_array(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    srand(time(NULL));
    DynamicArray *arr = create_array();
    for (int i = 0; i < 10; i++) {
        char element[MAX_LEN];
        snprintf(element, MAX_LEN, "Element %d", i);
        add_element(arr, element);
    }
    display_array(arr);
    free_array(arr);
    return 0;
}