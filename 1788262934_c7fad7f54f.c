#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct Node {
    char data[MAX_LEN];
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

Node* createNode(const char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode) {
        strncpy(newNode->data, data, MAX_LEN - 1);
        newNode->data[MAX_LEN - 1] = '\0';
        newNode->next = NULL;
    }
    return newNode;
}

void insertAtEnd(LinkedList* list, const char* data) {
    Node* newNode = createNode(data);
    if (newNode) {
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
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%s ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        char data[MAX_LEN];
        snprintf(data, MAX_LEN, "Node_%d", rand() % 100);
        insertAtEnd(&list, data);
    }

    printList(&list);

    Node* temp = list.head;
    while (temp != NULL) {
        Node* next = temp->next;
        free(temp);
        temp = next;
    }

    return 0;
}