#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void insert(LinkedList* list, Element e) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = e;
    newNode->next = list->head;
    list->head = newNode;
}

Element search(LinkedList* list, int key) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data.value == key) {
            return current->data;
        }
        current = current->next;
    }
    Element notFound = { -1 };
    return notFound;
}

int main() {
    LinkedList list = { NULL };
    srand(time(0));

    for (int i = 0; i < 10; i++) {
        Element e = { rand() % 100 };
        insert(&list, e);
    }

    int key;
    printf("Enter a key to search: ");
    scanf("%d", &key);

    Element result = search(&list, key);
    if (result.value != -1) {
        printf("Element found: %d\n", result.value);
    } else {
        printf("Element not found\n");
    }

    return 0;
}