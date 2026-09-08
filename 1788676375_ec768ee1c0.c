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

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertAtEnd(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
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

int getMiddleElement(LinkedList* list) {
    if (list->head == NULL) {
        return -1;
    }

    Node* slow = list->head;
    Node* fast = list->head;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow->data;
}

int main() {
    srand(time(0));

    LinkedList* list = createLinkedList();

    for (int i = 0; i < 10; i++) {
        insertAtEnd(list, rand() % 100);
    }

    int middleElement = getMiddleElement(list);
    printf("Middle element: %d\n", middleElement);

    return 0;
}