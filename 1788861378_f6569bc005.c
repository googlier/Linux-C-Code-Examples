#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, Element element) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = element;
    newNode->next = list->head;
    list->head = newNode;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data.value);
        current = current->next;
    }
    printf("NULL\n");
}

void shuffleArray(Element* array, int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    LinkedList list;
    init(&list);

    Element elements[SIZE];
    for (int i = 0; i < SIZE; i++) {
        elements[i].value = i + 1;
    }

    shuffleArray(elements, SIZE);

    for (int i = 0; i < SIZE; i++) {
        insert(&list, elements[i]);
    }

    printList(&list);

    return 0;
}