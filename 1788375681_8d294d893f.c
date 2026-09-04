#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int length;
} List;

void initialize(List *list) {
    list->length = 0;
}

void add(List *list, int value) {
    if (list->length < SIZE) {
        list->data[list->length++] = value;
    } else {
        printf("List is full\n");
    }
}

int remove_last(List *list) {
    if (list->length > 0) {
        return list->data[--list->length];
    } else {
        printf("List is empty\n");
        return -1;
    }
}

void print_list(List *list) {
    for (int i = 0; i < list->length; i++) {
        printf("%d ", list->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    List list;
    initialize(&list);

    for (int i = 0; i < SIZE + 1; i++) {
        add(&list, rand() % 100);
    }

    print_list(&list);

    int removed_value = remove_last(&list);
    if (removed_value != -1) {
        printf("Removed value: %d\n", removed_value);
    }

    print_list(&list);

    return 0;
}