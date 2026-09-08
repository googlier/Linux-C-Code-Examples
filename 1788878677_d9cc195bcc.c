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

void freeInstance() {
    free(instance);
    instance = NULL;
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

void removeObserver(Observer** head, int value) {
    Observer* temp = *head;
    Observer* prev = NULL;
    while (temp != NULL) {
        if (temp->value == value) {
            if (prev == NULL) {
                *head = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

void notifyObservers(Observer* head) {
    Observer* temp = head;
    while (temp != NULL) {
        printf("Observer value: %d\n", temp->value);
        temp = temp->next;
    }
}

int main() {
    srand(time(NULL));

    Observer* observers = NULL;
    addObserver(&observers, getInstance()[0]);

    printf("Singleton value: %d\n", *getInstance());

    notifyObservers(observers);

    removeObserver(&observers, getInstance()[0]);

    freeInstance();

    return 0;
}