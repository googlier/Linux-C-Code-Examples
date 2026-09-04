#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
} Item;

typedef struct Node {
    Item item;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void push(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = list->head;
    list->head = newNode;
}

Item pop(LinkedList* list) {
    if (list->head == NULL) {
        Item emptyItem = {0};
        return emptyItem;
    }
    Node* temp = list->head;
    Item item = temp->item;
    list->head = temp->next;
    free(temp);
    return item;
}

void displayList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->item.number);
        current = current->next;
    }
    printf("\n");
}

void insertAfter(LinkedList* list, Node* prevNode, Item item) {
    if (prevNode == NULL) {
        printf("the given previous node cannot be NULL");
        return;
    }
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = prevNode->next;
    prevNode->next = newNode;
}

void deleteNode(LinkedList* list, Node* nodeToDelete) {
    if (list->head == nodeToDelete) {
        list->head = nodeToDelete->next;
        free(nodeToDelete);
        return;
    }
    Node* current = list->head;
    while (current != NULL && current->next != nodeToDelete) {
        current = current->next;
    }
    if (current == NULL) {
        printf("Given node is not present in Linked List");
        return;
    }
    current->next = nodeToDelete->next;
    free(nodeToDelete);
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        push(&list, item);
    }

    displayList(&list);

    Node* temp = list.head;
    while (temp != NULL) {
        deleteNode(&list, temp);
        temp = temp->next;
    }

    return 0;
}