#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Element;

typedef struct {
    Element** elements;
    int size;
    int capacity;
} Bag;

Bag* create_bag(int initial_capacity) {
    Bag* bag = (Bag*)malloc(sizeof(Bag));
    bag->elements = (Element**)malloc(initial_capacity * sizeof(Element*));
    bag->size = 0;
    bag->capacity = initial_capacity;
    return bag;
}

void add_element(Bag* bag, Element* element) {
    if (bag->size == bag->capacity) {
        bag->capacity *= 2;
        bag->elements = (Element**)realloc(bag->elements, bag->capacity * sizeof(Element*));
    }
    bag->elements[bag->size++] = element;
}

Element* remove_element(Bag* bag, int index) {
    if (index < 0 || index >= bag->size) {
        return NULL;
    }
    Element* element = bag->elements[index];
    for (int i = index; i < bag->size - 1; i++) {
        bag->elements[i] = bag->elements[i + 1];
    }
    bag->size--;
    return element;
}

void free_bag(Bag* bag) {
    for (int i = 0; i < bag->size; i++) {
        free(bag->elements[i]);
    }
    free(bag->elements);
    free(bag);
}

int main() {
    srand(time(NULL));
    Bag* bag = create_bag(2);
    for (int i = 0; i < 10; i++) {
        Element* element = (Element*)malloc(sizeof(Element));
        element->data = rand() % 100;
        add_element(bag, element);
    }
    for (int i = 0; i < bag->size; i++) {
        printf("Element %d: %d\n", i, bag->elements[i]->data);
    }
    for (int i = 0; i < bag->size; i++) {
        Element* element = remove_element(bag, rand() % bag->size);
        if (element) {
            printf("Removed Element: %d\n", element->data);
            free(element);
        }
    }
    free_bag(bag);
    return 0;
}