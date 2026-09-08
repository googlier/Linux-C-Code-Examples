#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

void append(List* list, int value) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->value = value;
    new_node->next = NULL;

    if (list->head == NULL) {
        list->head = new_node;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void print_list(List* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");
}

void sort_list(List* list) {
    if (list->head == NULL) return;

    Node* current = list->head;
    while (current != NULL) {
        Node* index = current->next;
        int temp;

        while (index != NULL) {
            if (current->value > index->value) {
                temp = current->value;
                current->value = index->value;
                index->value = temp;
            }
            index = index->next;
        }
        current = current->next;
    }
}

int main() {
    srand(time(0));
    List list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    printf("Original list: ");
    print_list(&list);

    sort_list(&list);

    printf("Sorted list: ");
    print_list(&list);

    return 0;
}