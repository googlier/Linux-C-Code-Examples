#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int value;
    struct Observer* next;
} Observer;

Observer* createObserver() {
    Observer* obs = (Observer*)malloc(sizeof(Observer));
    obs->value = rand() % 100;
    obs->next = NULL;
    return obs;
}

void addObserver(Observer** head, Observer* obs) {
    if (*head == NULL) {
        *head = obs;
    } else {
        Observer* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = obs;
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

    int* singletonValue = getInstance();
    printf("Singleton value: %d\n", *singletonValue);

    Observer* head = NULL;
    for (int i = 0; i < 5; i++) {
        addObserver(&head, createObserver());
    }

    notifyObservers(head);

    return 0;
}