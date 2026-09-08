#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generate_random_number(int range) {
    return rand() % range;
}

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* create_node(int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

void insert_node(Node** head, int data) {
    Node* new_node = create_node(data);
    if (*head == NULL) {
        *head = new_node;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

Node* merge_sorted_lists(Node* list1, Node* list2) {
    if (list1 == NULL) return list2;
    if (list2 == NULL) return list1;

    if (list1->data < list2->data) {
        list1->next = merge_sorted_lists(list1->next, list2);
        return list1;
    } else {
        list2->next = merge_sorted_lists(list1, list2->next);
        return list2;
    }
}

void print_list(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));

    Node* list1 = NULL;
    Node* list2 = NULL;

    for (int i = 0; i < 5; i++) {
        insert_node(&list1, generate_random_number(100));
        insert_node(&list2, generate_random_number(100));
    }

    printf("List 1: ");
    print_list(list1);

    printf("List 2: ");
    print_list(list2);

    Node* merged_list = merge_sorted_lists(list1, list2);

    printf("Merged List: ");
    print_list(merged_list);

    return 0;
}