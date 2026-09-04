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

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int deleteNode(LinkedList* list, int key) {
    Node* temp = list->head;
    Node* prev = NULL;

    if (temp != NULL && temp->data == key) {
        list->head = temp->next;
        free(temp);
        return 1;
    }

    while (temp != NULL && temp->data != key) {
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

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));
    LinkedList* list = createLinkedList();

    for (int i = 0; i < 10; i++) {
        insertNode(list, rand() % 100);
    }

    printf("Original List: ");
    printList(list);

    int key = rand() % 100;
    if (deleteNode(list, key)) {
        printf("Deleted %d from the list\n", key);
    } else {
        printf("%d not found in the list\n", key);
    }

    printf("List after deletion: ");
    printList(list);

    free(list);
    return 0;
}