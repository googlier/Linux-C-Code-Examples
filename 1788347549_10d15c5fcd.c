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

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void append(LinkedList* list, int data) {
    Node* newNode = createNode(data);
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
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void shuffleList(LinkedList* list) {
    if (list->head == NULL || list->head->next == NULL) {
        return;
    }
    srand(time(NULL));
    Node* current = list->head;
    while (current != NULL) {
        int randomIndex = rand() % (list->head->next == NULL ? 1 : list->head->next->data);
        Node* temp = list->head;
        for (int i = 0; i < randomIndex; i++) {
            temp = temp->next;
        }
        int tempData = current->data;
        current->data = temp->data;
        temp->data = tempData;
        current = current->next;
    }
}

int main() {
    LinkedList list;
    list.head = NULL;
    append(&list, 1);
    append(&list, 2);
    append(&list, 3);
    append(&list, 4);
    append(&list, 5);
    printf("Original List: ");
    printList(&list);
    shuffleList(&list);
    printf("Shuffled List: ");
    printList(&list);
    return 0;
}