#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* data;
    int size;
    int capacity;
} List;

void init_list(List* list, int capacity) {
    list->data = (Node*)malloc(capacity * sizeof(Node));
    list->size = 0;
    list->capacity = capacity;
}

void insert_list(List* list, int value) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->data = (Node*)realloc(list->data, list->capacity * sizeof(Node));
    }
    list->data[list->size].value = value;
    list->size++;
}

void print_list(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->data[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List list;
    init_list(&list, 5);
    for (int i = 0; i < 10; i++) {
        insert_list(&list, rand() % 100);
    }
    print_list(&list);
    free(list.data);
    return 0;
}