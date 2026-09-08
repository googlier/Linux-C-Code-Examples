#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int value;
    struct Observer* next;
} Observer;

Observer* createObserver(int value) {
    Observer* obs = (Observer*)malloc(sizeof(Observer));
    obs->value = value;
    obs->next = NULL;
    return obs;
}

void addObserver(Observer** head, int value) {
    Observer* newObs = createObserver(value);
    if (*head == NULL) {
        *head = newObs;
    } else {
        Observer* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newObs;
    }
}

void notifyObservers(Observer* head) {
    Observer* temp = head;
    while (temp != NULL) {
        printf("Observer %p: %d\n", temp, temp->value);
        temp = temp->next;
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Observer* head = NULL;
    addObserver(&head, 10);
    addObserver(&head, 20);
    addObserver(&head, 30);

    notifyObservers(head);

    return 0;
}