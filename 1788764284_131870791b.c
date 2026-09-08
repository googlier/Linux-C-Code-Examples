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

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void append(LinkedList* list, int data) {
    Node* newNode = createNode(data);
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

void display(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    printf("Original List: ");
    display(&list);

    // Implementing the Observer Pattern
    typedef struct Observer {
        void (*update)(int);
    } Observer;

    void observer1(int data) {
        printf("Observer 1: %d\n", data);
    }

    void observer2(int data) {
        printf("Observer 2: %d\n", data);
    }

    Observer obs1 = {observer1};
    Observer obs2 = {observer2};

    void notifyObservers(LinkedList* list, Observer* observers, int count) {
        Node* temp = list->head;
        for (int i = 0; i < count; i++) {
            while (temp != NULL) {
                observers[i].update(temp->data);
                temp = temp->next;
            }
        }
    }

    Observer observers[2] = {obs1, obs2};
    notifyObservers(&list, observers, 2);

    return 0;
}