#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int length;
} List;

List* create_list(int size) {
    List *list = malloc(sizeof(List));
    list->data = malloc(size * sizeof(int));
    list->length = size;
    for (int i = 0; i < size; i++) {
        list->data[i] = rand() % 100;
    }
    return list;
}

void print_list(List *list) {
    for (int i = 0; i < list->length; i++) {
        printf("%d ", list->data[i]);
    }
    printf("\n");
}

void insert_at_index(List *list, int index, int value) {
    if (index < 0 || index > list->length) {
        printf("Invalid index\n");
        return;
    }
    list->data = realloc(list->data, (list->length + 1) * sizeof(int));
    for (int i = list->length; i > index; i--) {
        list->data[i] = list->data[i - 1];
    }
    list->data[index] = value;
    list->length++;
}

int main() {
    srand(time(NULL));
    List *my_list = create_list(SIZE);
    printf("Original list: ");
    print_list(my_list);
    insert_at_index(my_list, 5, 999);
    printf("List after inserting 999 at index 5: ");
    print_list(my_list);
    free(my_list->data);
    free(my_list);
    return 0;
}