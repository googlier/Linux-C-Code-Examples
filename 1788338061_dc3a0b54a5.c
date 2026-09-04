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

void append(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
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

int findMiddle(LinkedList* list) {
    Node* slow = list->head;
    Node* fast = list->head;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow->data.value;
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    int middle = findMiddle(&list);
    printf("Middle element: %d\n", middle);

    return 0;
}