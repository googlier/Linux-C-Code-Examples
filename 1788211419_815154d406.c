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
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;

    if (list->head == NULL) {
        list->head = new_node;
        return;
    }

    Node* last = list->head;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = new_node;
}

Node* reverse(Node* head) {
    Node* prev = NULL;
    Node* current = head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

LinkedList* reverseLinkedList(LinkedList* list) {
    LinkedList* new_list = (LinkedList*)malloc(sizeof(LinkedList));
    new_list->head = reverse(list->head);
    return new_list;
}

void printList(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;

    for (int i = 0; i < 10; i++) {
        append(list, rand() % 100);
    }

    printf("Original List: ");
    printList(list->head);

    LinkedList* reversedList = reverseLinkedList(list);

    printf("Reversed List: ");
    printList(reversedList->head);

    free(reversedList);
    free(list);

    return 0;
}