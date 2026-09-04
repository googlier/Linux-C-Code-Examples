#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    size_t size;
} List;

void initList(List* list, size_t size) {
    list->data = malloc(size * sizeof(int));
    list->size = size;
}

void freeList(List* list) {
    free(list->data);
}

void insert(List* list, int value) {
    int* newData = realloc(list->data, (list->size + 1) * sizeof(int));
    if (newData) {
        newData[list->size] = value;
        list->data = newData;
        list->size++;
    }
}

int removeLast(List* list) {
    if (list->size > 0) {
        int value = list->data[list->size - 1];
        list->size--;
        int* newData = realloc(list->data, list->size * sizeof(int));
        if (newData) {
            list->data = newData;
        }
        return value;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list, 0);

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    printf("List before removal: ");
    for (size_t i = 0; i < list.size; i++) {
        printf("%d ", list.data[i]);
    }
    printf("\n");

    for (int i = 0; i < 5; i++) {
        int removed = removeLast(&list);
        if (removed != -1) {
            printf("Removed: %d\n", removed);
        }
    }

    printf("List after removal: ");
    for (size_t i = 0; i < list.size; i++) {
        printf("%d ", list.data[i]);
    }
    printf("\n");

    freeList(&list);
    return 0;
}