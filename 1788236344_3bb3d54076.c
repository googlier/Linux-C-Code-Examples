#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char *name;
    int value;
} Product;

typedef struct Node {
    Product data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList *list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void addNode(LinkedList *list, Product data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

Product* removeNode(LinkedList *list, char *name) {
    Node *temp = list->head;
    Node *prev = NULL;

    while (temp != NULL && strcmp(temp->data.name, name) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return NULL;

    if (prev == NULL) {
        list->head = temp->next;
    } else {
        prev->next = temp->next;
    }

    Product *removedData = (Product*)malloc(sizeof(Product));
    *removedData = temp->data;
    free(temp);

    return removedData;
}

void displayList(LinkedList *list) {
    Node *temp = list->head;
    while (temp != NULL) {
        printf("%s: %d\n", temp->data.name, temp->data.value);
        temp = temp->next;
    }
}

int main() {
    srand(time(0));

    LinkedList *list = createLinkedList();

    Product product1 = {"Apple", 1};
    Product product2 = {"Banana", 2};
    Product product3 = {"Cherry", 3};

    addNode(list, product1);
    addNode(list, product2);
    addNode(list, product3);

    displayList(list);

    Product *removedProduct = removeNode(list, "Banana");

    if (removedProduct != NULL) {
        printf("Removed: %s: %d\n", removedProduct->name, removedProduct->value);
        free(removedProduct);
    }

    displayList(list);

    return 0;
}