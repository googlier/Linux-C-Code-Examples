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
        return;
    }
    Node* temp = list->head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

int search(LinkedList* list, int target) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->data == target) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

void deleteNode(LinkedList* list, int key) {
    Node* temp = list->head, *prev = NULL;

    if (temp != NULL && temp->data == key) {
        list->head = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return;

    prev->next = temp->next;

    free(temp);
}

void displayList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));

    LinkedList list;
    list.head = NULL;

    int n = 10;
    for (int i = 0; i < n; i++) {
        append(&list, rand() % 100);
    }

    printf("Original List:\n");
    displayList(&list);

    int target = rand() % 100;
    if (search(&list, target)) {
        printf("Element %d found in the list\n", target);
    } else {
        printf("Element %d not found in the list\n", target);
    }

    int key = rand() % 100;
    deleteNode(&list, key);
    printf("List after deleting element %d:\n", key);
    displayList(&list);

    return 0;
}