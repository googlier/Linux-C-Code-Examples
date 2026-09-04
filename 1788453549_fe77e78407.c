#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int size;
    int *elements;
} Array;

typedef struct {
    Array *array;
    int (*add)(struct Array *, int);
    void (*display)(struct Array *);
} ArrayManager;

int addElement(Array *array, int element) {
    array->elements = (int *)realloc(array->elements, (array->size + 1) * sizeof(int));
    if (array->elements == NULL) {
        return -1;
    }
    array->elements[array->size] = element;
    array->size++;
    return 0;
}

void displayArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

ArrayManager* createArrayManager() {
    ArrayManager *manager = (ArrayManager *)malloc(sizeof(ArrayManager));
    manager->array = (Array *)malloc(sizeof(Array));
    manager->array->size = 0;
    manager->array->elements = NULL;
    manager->add = addElement;
    manager->display = displayArray;
    return manager;
}

void freeArrayManager(ArrayManager *manager) {
    free(manager->array->elements);
    free(manager->array);
    free(manager);
}

int main() {
    ArrayManager *manager = createArrayManager();
    if (manager == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    int elements[] = {5, 3, 9, 1, 7};
    int num_elements = sizeof(elements) / sizeof(elements[0]);

    for (int i = 0; i < num_elements; i++) {
        if (manager->add(manager->array, elements[i]) != 0) {
            fprintf(stderr, "Failed to add element to array\n");
            freeArrayManager(manager);
            return 1;
        }
    }

    manager->display(manager->array);

    freeArrayManager(manager);
    return 0;
}