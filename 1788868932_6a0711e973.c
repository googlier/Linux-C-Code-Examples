#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void append(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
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

void shuffleArray(int arr[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void sortLinkedList(LinkedList* list) {
    Node* current = list->head;
    int arr[ARRAY_SIZE] = {0};
    int count = 0;
    while (current != NULL) {
        arr[count++] = current->data;
        current = current->next;
    }
    shuffleArray(arr, count);
    current = list->head;
    int i = 0;
    while (current != NULL) {
        current->data = arr[i++];
        current = current->next;
    }
}

int main() {
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        append(&list, i);
    }

    sortLinkedList(&list);

    Node* temp = list.head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    return 0;
}