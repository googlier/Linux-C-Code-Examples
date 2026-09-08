#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Number;

typedef struct Node {
    Number data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

Node* createNode(Number data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertAtEnd(LinkedList* list, Number data) {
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

void shuffle(LinkedList* list) {
    srand(time(NULL));
    Node* temp = list->head;
    while (temp != NULL) {
        int randomIndex = rand() % (MAX_NUM + 1);
        Node* randomNode = list->head;
        for (int i = 0; i < randomIndex; i++) {
            randomNode = randomNode->next;
        }
        int tempValue = temp->data.value;
        temp->data.value = randomNode->data.value;
        randomNode->data.value = tempValue;
        temp = temp->next;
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

int main() {
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i <= MAX_NUM; i++) {
        Number number = {i};
        insertAtEnd(&list, number);
    }

    shuffle(&list);

    printList(&list);

    return 0;
}