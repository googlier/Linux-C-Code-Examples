#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct {
    Item **items;
    int capacity;
    int size;
} List;

List* list_create(int capacity) {
    List *list = (List *)malloc(sizeof(List));
    list->items = (Item **)malloc(capacity * sizeof(Item *));
    list->capacity = capacity;
    list->size = 0;
    return list;
}

void list_destroy(List *list) {
    for (int i = 0; i < list->size; i++) {
        free(list->items[i]);
    }
    free(list->items);
    free(list);
}

void list_add(List *list, Item *item) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->items = (Item **)realloc(list->items, list->capacity * sizeof(Item *));
    }
    list->items[list->size++] = item;
}

Item* list_get(List *list, int index) {
    if (index >= 0 && index < list->size) {
        return list->items[index];
    }
    return NULL;
}

void list_remove(List *list, int index) {
    if (index >= 0 && index < list->size) {
        free(list->items[index]);
        for (int i = index; i < list->size - 1; i++) {
            list->items[i] = list->items[i + 1];
        }
        list->size--;
    }
}

void list_print(List *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->items[i]->value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List *list = list_create(5);
    for (int i = 0; i < 10; i++) {
        Item *item = (Item *)malloc(sizeof(Item));
        item->value = rand() % 100;
        list_add(list, item);
    }
    printf("List: ");
    list_print(list);
    list_remove(list, 5);
    printf("List after removal: ");
    list_print(list);
    list_destroy(list);
    return 0;
}