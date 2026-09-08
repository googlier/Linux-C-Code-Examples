#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

Node* createNode(Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = NULL;
    return newNode;
}

void insertAtEnd(LinkedList* list, Item item) {
    Node* newNode = createNode(item);
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data.value);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        insertAtEnd(&list, item);
    }

    printf("Original List: ");
    printList(&list);

    return 0;
}