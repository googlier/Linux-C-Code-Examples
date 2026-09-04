#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Node;

Node* create_node(int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->value = value;
    return node;
}

void insert_node(Node** head, Node* node) {
    if (*head == NULL) {
        *head = node;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = node;
    }
}

Node* merge_sorted_lists(Node* list1, Node* list2) {
    Node* result = NULL;
    if (list1 == NULL) return list2;
    if (list2 == NULL) return list1;

    if (list1->value <= list2->value) {
        result = list1;
        result->next = merge_sorted_lists(list1->next, list2);
    } else {
        result = list2;
        result->next = merge_sorted_lists(list1, list2->next);
    }
    return result;
}

int main() {
    srand(time(0));

    Node* list1 = NULL;
    Node* list2 = NULL;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert_node(&list1, create_node(rand() % 100));
        insert_node(&list2, create_node(rand() % 100));
    }

    Node* merged_list = merge_sorted_lists(list1, list2);

    printf("Merged List: ");
    Node* temp = merged_list;
    while (temp != NULL) {
        printf("%d ", temp->value);
        temp = temp->next;
    }

    return 0;
}