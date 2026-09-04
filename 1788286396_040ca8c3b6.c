#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int count;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->count = 0;
}

void addNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
    list->count++;
}

int removeNode(LinkedList* list, int data) {
    Node* current = list->head;
    Node* prev = NULL;
    while (current != NULL) {
        if (current->data == data) {
            if (prev == NULL) {
                list->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            list->count--;
            return 1;
        }
        prev = current;
        current = current->next;
    }
    return 0;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        int data = rand() % 100;
        addNode(&list, data);
    }

    printf("Original List: ");
    printList(&list);

    int removeData = rand() % 100;
    if (removeNode(&list, removeData)) {
        printf("Removed %d from the list\n", removeData);
    } else {
        printf("Failed to remove %d from the list\n", removeData);
    }

    printf("Updated List: ");
    printList(&list);

    return 0;
}