#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Observer Design Pattern
typedef struct Observer {
    int value;
    struct Observer *next;
} Observer;

Observer* createObserver(int value) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->value = value;
    observer->next = NULL;
    return observer;
}

void addObserver(Observer** head, Observer* observer) {
    if (*head == NULL) {
        *head = observer;
    } else {
        Observer* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void notifyObservers(Observer* head) {
    Observer* current = head;
    while (current != NULL) {
        printf("Observer value: %d\n", current->value);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Observer* head = NULL;
    addObserver(&head, createObserver(10));
    addObserver(&head, createObserver(20));
    addObserver(&head, createObserver(30));

    notifyObservers(head);

    return 0;
}