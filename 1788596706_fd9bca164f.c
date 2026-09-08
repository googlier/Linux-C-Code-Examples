#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct LinkedList {
    Node *head;
} LinkedList;

void initializeList(LinkedList *list) {
    list->head = NULL;
}

void insertNode(LinkedList *list, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

void displayList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void shuffleList(LinkedList *list) {
    if (list->head == NULL || list->head->next == NULL) {
        return;
    }

    srand(time(NULL));
    Node *current = list->head;
    Node *next = current->next;
    Node *temp;

    while (next != NULL) {
        temp = next->next;
        int randomIndex = rand() % (MAX_NUM + 1);
        Node *randomNode = list->head;
        while (randomIndex > 0 && randomNode->next != NULL) {
            randomNode = randomNode->next;
            randomIndex--;
        }

        if (randomNode != next) {
            temp = next->next;
            next->next = current;
            current->next = temp;

            if (randomNode == list->head) {
                list->head = next;
            } else {
                Node *prevRandomNode = list->head;
                while (prevRandomNode->next != randomNode) {
                    prevRandomNode = prevRandomNode->next;
                }
                prevRandomNode->next = next;
            }

            if (temp == list->head) {
                list->head = current;
            } else {
                Node *prevTempNode = list->head;
                while (prevTempNode->next != temp) {
                    prevTempNode = prevTempNode->next;
                }
                prevTempNode->next = current;
            }

            current = next;
            next = temp;
        }

        next = temp;
    }
}

int main() {
    LinkedList list;
    initializeList(&list);

    for (int i = 1; i <= 10; i++) {
        insertNode(&list, i);
    }

    printf("Original List:\n");
    displayList(&list);

    shuffleList(&list);

    printf("Shuffled List:\n");
    displayList(&list);

    return 0;
}