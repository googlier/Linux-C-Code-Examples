#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int size;
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
    list->size = 0;
}

void add(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
    list->size++;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void removeDuplicates(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        Node* runner = current;
        while (runner->next != NULL) {
            if (runner->next->data == current->data) {
                Node* temp = runner->next;
                runner->next = runner->next->next;
                free(temp);
            } else {
                runner = runner->next;
            }
        }
        current = current->next;
    }
}

int main() {
    srand(time(0));
    LinkedList list;
    init(&list);

    for (int i = 0; i < 10; i++) {
        add(&list, rand() % 5);
    }

    printf("Original List: ");
    printList(&list);

    removeDuplicates(&list);

    printf("List after removing duplicates: ");
    printList(&list);

    return 0;
}