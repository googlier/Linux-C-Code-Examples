#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
    size_t length;
} String;

String create_string(const char *str) {
    String s;
    s.data = strdup(str);
    s.length = strlen(str);
    return s;
}

void free_string(String *s) {
    free(s->data);
    s->data = NULL;
    s.length = 0;
}

typedef struct {
    String *elements;
    size_t size;
    size_t capacity;
} Array;

Array create_array(size_t initial_capacity) {
    Array arr;
    arr.elements = malloc(initial_capacity * sizeof(String));
    arr.size = 0;
    arr.capacity = initial_capacity;
    return arr;
}

void free_array(Array *arr) {
    for (size_t i = 0; i < arr->size; ++i) {
        free_string(&arr->elements[i]);
    }
    free(arr->elements);
    arr->elements = NULL;
    arr->size = 0;
    arr->capacity = 0;
}

void add_element(Array *arr, const char *str) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->elements = realloc(arr->elements, arr->capacity * sizeof(String));
    }
    arr->elements[arr->size++] = create_string(str);
}

void shuffle_array(Array *arr) {
    srand(time(NULL));
    for (size_t i = arr->size - 1; i > 0; --i) {
        size_t j = rand() % (i + 1);
        String temp = arr->elements[i];
        arr->elements[i] = arr->elements[j];
        arr->elements[j] = temp;
    }
}

void print_array(Array *arr) {
    for (size_t i = 0; i < arr->size; ++i) {
        printf("%s ", arr->elements[i].data);
    }
    printf("\n");
}

int main() {
    Array words = create_array(10);
    add_element(&words, "hello");
    add_element(&words, "world");
    add_element(&words, "this");
    add_element(&words, "is");
    add_element(&words, "a");
    add_element(&words, "test");
    add_element(&words, "program");
    add_element(&words, "using");
    add_element(&words, "the");
    add_element(&words, "shuffle");

    shuffle_array(&words);

    print_array(&words);

    free_array(&words);

    return 0;
}