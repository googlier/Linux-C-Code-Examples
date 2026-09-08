#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void display(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void swap(Node* a, Node* b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
}

void bubbleSort(LinkedList* list) {
    int n = 0;
    Node* temp = list->head;
    while (temp != NULL) {
        temp = temp->next;
        n++;
    }

    for (int i = 0; i < n - 1; i++) {
        Node* prev = NULL;
        Node* curr = list->head;
        for (int j = 0; j < n - i - 1; j++) {
            if (curr->data > curr->next->data) {
                swap(curr, curr->next);
                if (prev == NULL) {
                    list->head = curr->next;
                } else {
                    prev->next = curr->next;
                }
                curr->next = curr->next->next;
                prev = curr->next->prev;
                curr->next->prev = curr;
                curr = prev;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    LinkedList list = {NULL};
    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    printf("Original list: ");
    display(&list);

    bubbleSort(&list);

    printf("Sorted list: ");
    display(&list);

    return 0;
}