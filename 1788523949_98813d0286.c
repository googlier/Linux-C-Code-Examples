#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertNode(Node** head, int data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void shuffleArray(int arr[], int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void fillArrayWithRandomNumbers(int arr[], int size, int range) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % range;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[SIZE];
    fillArrayWithRandomNumbers(arr, SIZE, 100);
    printf("Original Array: ");
    printArray(arr, SIZE);

    shuffleArray(arr, SIZE);
    printf("Shuffled Array: ");
    printArray(arr, SIZE);

    Node* head = NULL;
    for (int i = 0; i < SIZE; i++) {
        insertNode(&head, arr[i]);
    }

    printf("Linked List: ");
    Node* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");

    return 0;
}