#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

void displayList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

Node* reverseList(Node* head) {
    Node* prev = NULL;
    Node* current = head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        insertNode(&list, rand() % 100);
    }

    printf("Original List:\n");
    displayList(&list);

    Node* reversedHead = reverseList(list.head);

    LinkedList reversedList;
    initList(&reversedList);
    reversedList.head = reversedHead;

    printf("Reversed List:\n");
    displayList(&reversedList);

    return 0;
}