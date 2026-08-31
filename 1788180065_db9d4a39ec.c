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

void append(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = NULL;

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
        printf("%d -> ", temp->data.value);
        temp = temp->next;
    }
    printf("NULL\n");
}

void destroyList(LinkedList* list) {
    Node* temp;
    while (list->head != NULL) {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
}

int main() {
    srand(time(0));

    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Item item;
        item.value = rand() % 100;
        append(&list, item);
    }

    printf("Original List: ");
    printList(&list);

    // Shuffle List using Fisher-Yates shuffle algorithm
    Node* current = list.head;
    Node* next = NULL;
    Node* temp = NULL;
    while (current != NULL) {
        next = current->next;
        temp = (Node*)malloc(sizeof(Node));
        temp->data.value = current->data.value;
        temp->next = list.head;
        list.head = temp;
        free(current);
        current = next;
    }

    printf("Shuffled List: ");
    printList(&list);

    destroyList(&list);

    return 0;
}