#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
    int length;
} String;

typedef struct {
    String *elements;
    int size;
    int capacity;
} Vector;

void vector_init(Vector *vec, int initial_capacity) {
    vec->elements = (String *)malloc(initial_capacity * sizeof(String));
    vec->size = 0;
    vec->capacity = initial_capacity;
}

void vector_add(Vector *vec, const char *str) {
    if (vec->size >= vec->capacity) {
        vec->capacity *= 2;
        vec->elements = (String *)realloc(vec->elements, vec->capacity * sizeof(String));
    }
    vec->elements[vec->size].data = strdup(str);
    vec->elements[vec->size].length = strlen(str);
    vec->size++;
}

void vector_free(Vector *vec) {
    for (int i = 0; i < vec->size; i++) {
        free(vec->elements[i].data);
    }
    free(vec->elements);
}

void swap(String *a, String *b) {
    String temp = *a;
    *a = *b;
    *b = temp;
}

void sort_vector(Vector *vec) {
    for (int i = 0; i < vec->size - 1; i++) {
        for (int j = i + 1; j < vec->size; j++) {
            if (vec->elements[i].length > vec->elements[j].length) {
                swap(&vec->elements[i], &vec->elements[j]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Vector vec;
    vector_init(&vec, 10);

    for (int i = 0; i < 10; i++) {
        int len = rand() % MAX_STR_LEN + 1;
        char *str = (char *)malloc(len * sizeof(char));
        for (int j = 0; j < len; j++) {
            str[j] = 'a' + rand() % 26;
        }
        vector_add(&vec, str);
    }

    sort_vector(&vec);

    for (int i = 0; i < vec.size; i++) {
        printf("%s\n", vec.elements[i].data);
    }

    vector_free(&vec);

    return 0;
}