#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void push(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int pop(LinkedList* list) {
    if (list->head == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = list->head;
    int poppedValue = temp->data;
    list->head = temp->next;
    free(temp);
    return poppedValue;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        push(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    printf("Popped Value: %d\n", pop(&list));

    printf("Updated List: ");
    printList(&list);

    return 0;
}