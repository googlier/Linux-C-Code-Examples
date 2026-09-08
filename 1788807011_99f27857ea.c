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

void init(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int removeElement(LinkedList* list, int data) {
    Node* temp = list->head;
    Node* prev = NULL;

    if (temp != NULL && temp->data == data) {
        list->head = temp->next;
        free(temp);
        return 1;
    }

    while (temp != NULL && temp->data != data) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        return 0;
    }

    prev->next = temp->next;
    free(temp);
    return 1;
}

void display(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    LinkedList list;
    init(&list);

    srand(time(0));
    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    printf("Original List:\n");
    display(&list);

    int elementToRemove = rand() % 100;
    if (removeElement(&list, elementToRemove)) {
        printf("Element %d removed successfully\n", elementToRemove);
    } else {
        printf("Element %d not found\n", elementToRemove);
    }

    printf("List after removal:\n");
    display(&list);

    return 0;
}