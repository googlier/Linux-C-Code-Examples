#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

void shuffle(LinkedList* list) {
    if (list->head == NULL) return;

    Node* current = list->head;
    Node* prev = NULL;

    while (current != NULL) {
        if (rand() % 2 == 0) {
            if (prev != NULL) {
                Node* next = current->next;
                current->next = next->next;
                next->next = list->head;
                list->head = next;
                prev->next = next;
                current = next->next;
            } else {
                Node* next = current->next;
                current->next = next->next;
                next->next = list->head;
                list->head = next;
                current = next->next;
            }
        } else {
            prev = current;
            current = current->next;
        }
    }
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
    srand(time(NULL));
    LinkedList list;
    init(&list);

    for (int i = 0; i < MAX; i++) {
        insert(&list, rand() % 100);
    }

    printf("Original list: ");
    printList(&list);

    shuffle(&list);

    printf("Shuffled list: ");
    printList(&list);

    return 0;
}