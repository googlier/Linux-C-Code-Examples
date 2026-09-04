#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

typedef struct {
    int value;
} Node;

Node* create_node(int value) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->value = value;
    return new_node;
}

void insert_node(Node** head, Node* new_node) {
    if (*head == NULL) {
        *head = new_node;
    } else {
        Node* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void free_list(Node* head) {
    Node* current = head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

Node* merge_sort(Node* head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Node* slow = head;
    Node* fast = head->next;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    Node* second_half = slow->next;
    slow->next = NULL;

    Node* first_half = head;
    first_half = merge_sort(first_half);
    second_half = merge_sort(second_half);

    return merge(first_half, second_half);
}

Node* merge(Node* first_half, Node* second_half) {
    Node* result = NULL;

    if (first_half == NULL) {
        return second_half;
    }
    if (second_half == NULL) {
        return first_half;
    }

    if (first_half->value <= second_half->value) {
        result = first_half;
        result->next = merge(first_half->next, second_half);
    } else {
        result = second_half;
        result->next = merge(first_half, second_half->next);
    }
    return result;
}

int main() {
    srand(time(NULL));
    Node* head = NULL;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert_node(&head, create_node(rand() % 10000));
    }

    head = merge_sort(head);

    Node* current = head;
    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");

    free_list(head);

    return 0;
}