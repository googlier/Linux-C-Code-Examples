#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item item;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void insert(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = list->head;
    list->head = newNode;
}

int removeMax(LinkedList* list) {
    int max = -1;
    Node* current = list->head;
    while (current != NULL) {
        if (current->item.value > max) {
            max = current->item.value;
        }
        current = current->next;
    }
    current = list->head;
    Node* prev = NULL;
    while (current != NULL) {
        if (current->item.value == max) {
            if (prev == NULL) {
                list->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            break;
        }
        prev = current;
        current = current->next;
    }
    return max;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        Item item;
        item.value = rand() % MAX;
        insert(&list, item);
    }

    printf("Original list:\n");
    Node* current = list.head;
    while (current != NULL) {
        printf("%d ", current->item.value);
        current = current->next;
    }
    printf("\n");

    int max = removeMax(&list);
    printf("Removed max: %d\n", max);

    printf("List after removal:\n");
    current = list.head;
    while (current != NULL) {
        printf("%d ", current->item.value);
        current = current->next;
    }
    printf("\n");

    return 0;
}