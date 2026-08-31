#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct node {
    int data;
    struct node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void init_list(LinkedList *list) {
    list->head = NULL;
}

void insert_node(LinkedList *list, int data) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = list->head;
    list->head = new_node;
}

void reverse_list(LinkedList *list) {
    Node *prev = NULL;
    Node *current = list->head;
    Node *next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    list->head = prev;
}

int find_middle(LinkedList *list) {
    Node *slow = list->head;
    Node *fast = list->head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow->data;
}

void free_list(LinkedList *list) {
    Node *current = list->head;
    Node *next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    srand(time(0));
    LinkedList list;
    init_list(&list);
    for (int i = 0; i < 10; i++) {
        insert_node(&list, rand() % 100);
    }
    printf("Original list: ");
    Node *current = list.head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
    reverse_list(&list);
    printf("Reversed list: ");
    current = list.head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
    int middle = find_middle(&list);
    printf("Middle element: %d\n", middle);
    free_list(&list);
    return 0;
}