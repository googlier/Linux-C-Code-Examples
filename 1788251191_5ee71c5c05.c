#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initializeList(LinkedList* list) {
    list->head = NULL;
}

void insertAtEnd(LinkedList* list, Data data) {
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

Data getMiddleNode(LinkedList* list) {
    Node* slow = list->head;
    Node* fast = list->head;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow->data;
}

int main() {
    LinkedList list;
    initializeList(&list);

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        Data data;
        data.value = rand() % 100;
        insertAtEnd(&list, data);
    }

    Data middle = getMiddleNode(&list);
    printf("Middle element: %d\n", middle.value);

    return 0;
}