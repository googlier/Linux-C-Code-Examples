#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int length;
} List;

void initList(List *list) {
    list->length = 0;
}

void insert(List *list, int value) {
    if (list->length < SIZE) {
        list->data[list->length++] = value;
    }
}

int find(List *list, int value) {
    for (int i = 0; i < list->length; i++) {
        if (list->data[i] == value) {
            return i;
        }
    }
    return -1;
}

void remove(List *list, int index) {
    if (index >= 0 && index < list->length) {
        for (int i = index; i < list->length - 1; i++) {
            list->data[i] = list->data[i + 1];
        }
        list->length--;
    }
}

void shuffle(List *list) {
    for (int i = list->length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = list->data[i];
        list->data[i] = list->data[j];
        list->data[j] = temp;
    }
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list);

    for (int i = 0; i < SIZE; i++) {
        insert(&list, i + 1);
    }

    printf("Original list: ");
    for (int i = 0; i < list.length; i++) {
        printf("%d ", list.data[i]);
    }
    printf("\n");

    shuffle(&list);

    printf("Shuffled list: ");
    for (int i = 0; i < list.length; i++) {
        printf("%d ", list.data[i]);
    }
    printf("\n");

    int value = list.data[SIZE / 2];
    int index = find(&list, value);

    if (index != -1) {
        printf("Value %d found at index %d\n", value, index);
        remove(&list, index);

        printf("List after removal: ");
        for (int i = 0; i < list.length; i++) {
            printf("%d ", list.data[i]);
        }
        printf("\n");
    } else {
        printf("Value %d not found\n", value);
    }

    return 0;
}