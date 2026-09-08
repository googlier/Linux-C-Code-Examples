#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node nodes[ARRAY_SIZE];
    int count;
} List;

void insert(List *list, int value) {
    if (list->count < ARRAY_SIZE) {
        list->nodes[list->count].value = value;
        list->count++;
    }
}

int search(List *list, int value) {
    for (int i = 0; i < list->count; i++) {
        if (list->nodes[i].value == value) {
            return i;
        }
    }
    return -1;
}

void removeNode(List *list, int index) {
    if (index >= 0 && index < list->count) {
        for (int i = index; i < list->count - 1; i++) {
            list->nodes[i] = list->nodes[i + 1];
        }
        list->count--;
    }
}

int main() {
    srand(time(NULL));
    List list;
    list.count = 0;

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    int searchValue = rand() % 100;
    int index = search(&list, searchValue);

    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
        removeNode(&list, index);
        printf("Value %d removed\n", searchValue);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    return 0;
}