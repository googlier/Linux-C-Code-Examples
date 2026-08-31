#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item item;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
}

Node* createNode(Item item) {
    Node *node = (Node*)malloc(sizeof(Node));
    node->item = item;
    node->next = NULL;
    return node;
}

void append(LinkedList *list, Item item) {
    Node *node = createNode(item);
    if (list->head == NULL) {
        list->head = node;
    } else {
        Node *temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = node;
    }
}

Item removeFirst(LinkedList *list) {
    if (list->head == NULL) {
        Item nullItem = {0};
        return nullItem;
    }
    Item item = list->head->item;
    Node *temp = list->head;
    list->head = list->head->next;
    free(temp);
    return item;
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        append(&list, item);
    }

    printf("Original list:\n");
    Node *temp = list.head;
    while (temp != NULL) {
        printf("%d -> ", temp->item.value);
        temp = temp->next;
    }
    printf("NULL\n");

    printf("Removed item: %d\n", removeFirst(&list).value);

    printf("Modified list:\n");
    temp = list.head;
    while (temp != NULL) {
        printf("%d -> ", temp->item.value);
        temp = temp->next;
    }
    printf("NULL\n");

    return 0;
}