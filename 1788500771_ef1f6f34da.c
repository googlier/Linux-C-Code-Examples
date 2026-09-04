#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Element;

typedef struct {
    Element **elements;
    int size;
    int capacity;
} ArrayList;

void ArrayList_init(ArrayList *list, int initial_capacity) {
    list->elements = (Element **)malloc(initial_capacity * sizeof(Element *));
    list->size = 0;
    list->capacity = initial_capacity;
}

void ArrayList_add(ArrayList *list, Element *element) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->elements = (Element **)realloc(list->elements, list->capacity * sizeof(Element *));
    }
    list->elements[list->size++] = element;
}

void ArrayList_destroy(ArrayList *list) {
    for (int i = 0; i < list->size; i++) {
        free(list->elements[i]);
    }
    free(list->elements);
}

void printList(ArrayList *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->elements[i]->value);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    ArrayList list;
    ArrayList_init(&list, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        Element *element = (Element *)malloc(sizeof(Element));
        element->value = rand() % 100;
        ArrayList_add(&list, element);
    }

    printf("Original List: ");
    printList(&list);

    // Sorting the list using bubble sort
    for (int i = 0; i < list.size - 1; i++) {
        for (int j = 0; j < list.size - 1 - i; j++) {
            if (list.elements[j]->value > list.elements[j + 1]->value) {
                Element *temp = list.elements[j];
                list.elements[j] = list.elements[j + 1];
                list.elements[j + 1] = temp;
            }
        }
    }

    printf("Sorted List: ");
    printList(&list);

    ArrayList_destroy(&list);

    return 0;
}