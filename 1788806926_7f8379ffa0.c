#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char data[MAX_STR_LEN];
} StringContainer;

typedef struct {
    StringContainer* container;
    size_t size;
    size_t capacity;
} StringVector;

void StringVector_init(StringVector* vector) {
    vector->container = NULL;
    vector->size = 0;
    vector->capacity = 0;
}

void StringVector_resize(StringVector* vector, size_t new_capacity) {
    if (new_capacity > vector->capacity) {
        vector->container = (StringContainer*)realloc(vector->container, new_capacity * sizeof(StringContainer));
        vector->capacity = new_capacity;
    }
}

void StringVector_push_back(StringVector* vector, const char* str) {
    if (vector->size == vector->capacity) {
        StringVector_resize(vector, vector->capacity ? vector->capacity * 2 : 1);
    }
    strcpy(vector->container[vector->size].data, str);
    vector->size++;
}

void StringVector_free(StringVector* vector) {
    free(vector->container);
    vector->container = NULL;
    vector->size = 0;
    vector->capacity = 0;
}

int main() {
    StringVector vector;
    StringVector_init(&vector);

    srand(time(NULL));

    for (size_t i = 0; i < 10; i++) {
        int length = rand() % MAX_STR_LEN + 1;
        char* str = (char*)malloc(length * sizeof(char));
        for (size_t j = 0; j < length; j++) {
            str[j] = 'a' + rand() % 26;
        }
        StringVector_push_back(&vector, str);
        free(str);
    }

    for (size_t i = 0; i < vector.size; i++) {
        printf("%s\n", vector.container[i].data);
    }

    StringVector_free(&vector);

    return 0;
}