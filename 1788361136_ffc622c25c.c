#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} List;

void initList(List *list) {
    list->size = 0;
}

void add(List *list, int value) {
    if (list->size < MAX) {
        list->data[list->size++] = value;
    }
}

void shuffle(List *list) {
    srand(time(NULL));
    for (int i = list->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = list->data[i];
        list->data[i] = list->data[j];
        list->data[j] = temp;
    }
}

int main() {
    List list;
    initList(&list);

    for (int i = 0; i < MAX; i++) {
        add(&list, i);
    }

    shuffle(&list);

    for (int i = 0; i < list.size; i++) {
        printf("%d ", list.data[i]);
    }

    return 0;
}