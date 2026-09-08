#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} LinkedList;

void initList(LinkedList* list) {
    list->head = list->tail = NULL;
}

void append(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (list->head == NULL) {
        list->head = list->tail = newNode;
    } else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

void reverseList(LinkedList* list) {
    Node* prev = NULL;
    Node* current = list->head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    list->tail = list->head;
    list->head = prev;
}

int main() {
    LinkedList list;
    initList(&list);
    char input[MAX_LEN];
    printf("Enter numbers separated by spaces (e.g., 1 2 3 4 5): ");
    fgets(input, MAX_LEN, stdin);
    char* token = strtok(input, " ");
    while (token != NULL) {
        append(&list, atoi(token));
        token = strtok(NULL, " ");
    }
    printf("Original list: ");
    printList(&list);
    reverseList(&list);
    printf("Reversed list: ");
    printList(&list);
    return 0;
}