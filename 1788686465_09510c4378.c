#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

Node* createNode(Element data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void append(LinkedList* list, Element data) {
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

int search(LinkedList* list, int target) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->data.value == target) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

void deleteNode(LinkedList* list, int key) {
    Node* temp = list->head;
    Node* prev = NULL;

    if (temp != NULL && temp->data.value == key) {
        list->head = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp->data.value != key) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return;

    prev->next = temp->next;
    free(temp);
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data.value);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Element e = {rand() % 100};
        append(&list, e);
    }

    printf("Original List: ");
    printList(&list);

    int searchKey = rand() % 100;
    if (search(&list, searchKey)) {
        printf("Element %d found in the list\n", searchKey);
    } else {
        printf("Element %d not found in the list\n", searchKey);
    }

    int deleteKey = rand() % 100;
    deleteNode(&list, deleteKey);
    printf("After deleting %d: ", deleteKey);
    printList(&list);

    return 0;
}