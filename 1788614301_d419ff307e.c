#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
} LinkedList;

void initList(LinkedList* list, int size) {
    list->nodes = (Node*)malloc(size * sizeof(Node));
    list->size = size;
    srand(time(0));
    for (int i = 0; i < size; i++) {
        list->nodes[i].value = rand() % 100;
    }
}

void printList(LinkedList* list) {
    printf("List: ");
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

LinkedList* mergeLists(LinkedList* list1, LinkedList* list2) {
    LinkedList* merged = (LinkedList*)malloc(sizeof(LinkedList));
    merged->nodes = (Node*)malloc((list1->size + list2->size) * sizeof(Node));
    merged->size = list1->size + list2->size;
    int i, j, k = 0;
    for (i = 0, j = 0; i < list1->size && j < list2->size; k++) {
        if (list1->nodes[i].value <= list2->nodes[j].value) {
            merged->nodes[k] = list1->nodes[i];
            i++;
        } else {
            merged->nodes[k] = list2->nodes[j];
            j++;
        }
    }
    while (i < list1->size) {
        merged->nodes[k++] = list1->nodes[i++];
    }
    while (j < list2->size) {
        merged->nodes[k++] = list2->nodes[j++];
    }
    return merged;
}

void freeList(LinkedList* list) {
    free(list->nodes);
    free(list);
}

int main() {
    LinkedList list1, list2, *mergedList;
    initList(&list1, ARRAY_SIZE);
    initList(&list2, ARRAY_SIZE);
    printList(&list1);
    printList(&list2);
    mergedList = mergeLists(&list1, &list2);
    printList(mergedList);
    freeList(&list1);
    freeList(&list2);
    freeList(mergedList);
    return 0;
}