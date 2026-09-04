#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

void append(LinkedList* list, int data) {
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

int deleteMiddle(LinkedList* list) {
    if (list->head == NULL) {
        return -1;
    }
    if (list->head->next == NULL) {
        int data = list->head->data;
        free(list->head);
        list->head = NULL;
        return data;
    }
    Node* slow = list->head;
    Node* fast = list->head;
    Node* prev = NULL;
    while (fast != NULL && fast->next != NULL) {
        prev = slow;
        slow = slow->next;
        fast = fast->next->next;
    }
    prev->next = slow->next;
    int data = slow->data;
    free(slow);
    return data;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;
    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }
    printf("Original List: ");
    printList(&list);
    int deletedData = deleteMiddle(&list);
    printf("Middle Deleted: %d\n", deletedData);
    printf("Updated List: ");
    printList(&list);
    return 0;
}