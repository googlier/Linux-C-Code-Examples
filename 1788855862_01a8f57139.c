#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void push(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int pop(LinkedList* list) {
    if (list->head == NULL) {
        printf("Error: List is empty\n");
        return -1;
    }
    Node* temp = list->head;
    int poppedData = temp->data;
    list->head = temp->next;
    free(temp);
    return poppedData;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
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

    int popped = pop(&list);
    printf("Popped element: %d\n", popped);

    printf("Updated List: ");
    printList(&list);

    return 0;
}