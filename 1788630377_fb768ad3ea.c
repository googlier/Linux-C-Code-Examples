#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void append(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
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

void shuffleList(LinkedList* list) {
    srand(time(NULL));
    int count = 0;
    Node* current = list->head;
    while (current != NULL) {
        count++;
        current = current->next;
    }

    for (int i = 0; i < count; i++) {
        int j = rand() % (count - i) + i;
        Node* a = list->head;
        for (int k = 0; k < i; k++) {
            a = a->next;
        }
        Node* b = list->head;
        for (int k = 0; k < j; k++) {
            b = b->next;
        }
        Item temp = a->data;
        a->data = b->data;
        b->data = temp;
    }
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    LinkedList list;
    initList(&list);

    Item items[] = { {1}, {2}, {3}, {4}, {5} };
    for (int i = 0; i < 5; i++) {
        append(&list, items[i]);
    }

    printf("Original List: ");
    printList(&list);

    shuffleList(&list);

    printf("Shuffled List: ");
    printList(&list);

    return 0;
}