#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char *data;
    int length;
} String;

typedef struct Node {
    String str;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void initLinkedList(LinkedList *list) {
    list->head = NULL;
}

Node* createNode(const char *data) {
    Node *node = (Node*)malloc(sizeof(Node));
    node->str.data = strdup(data);
    node->str.length = strlen(data);
    node->next = NULL;
    return node;
}

void addNode(LinkedList *list, const char *data) {
    Node *newNode = createNode(data);
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node *current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void printList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%s\n", current->str.data);
        current = current->next;
    }
}

void freeList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        Node *next = current->next;
        free(current->str.data);
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initLinkedList(&list);

    int n = rand() % 10 + 5;
    for (int i = 0; i < n; i++) {
        char *data = (char*)malloc(MAX_LENGTH);
        for (int j = 0; j < MAX_LENGTH; j++) {
            data[j] = 'a' + rand() % 26;
        }
        data[MAX_LENGTH-1] = '\0';
        addNode(&list, data);
        free(data);
    }

    printList(&list);
    freeList(&list);

    return 0;
}