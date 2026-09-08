#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int size;
} List;

List* create_list() {
    List* list = (List*)malloc(sizeof(List));
    list->size = 0;
    return list;
}

void add(List* list, int value) {
    if (list->size < SIZE) {
        list->data[list->size++] = value;
    }
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(List* list) {
    for (int i = 0; i < list->size - 1; i++) {
        for (int j = 0; j < list->size - i - 1; j++) {
            if (list->data[j] > list->data[j + 1]) {
                swap(&list->data[j], &list->data[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    List* list = create_list();
    for (int i = 0; i < SIZE; i++) {
        add(list, rand() % 100);
    }

    bubble_sort(list);

    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->data[i]);
    }
    printf("\n");

    free(list);
    return 0;
}