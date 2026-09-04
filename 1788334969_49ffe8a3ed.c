#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* instance, int val) {
    instance->value = val;
}

int getValue(Singleton* instance) {
    return instance->value;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

Observer* createObserver(void (*update)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->next = NULL;
    observer->update = update;
    return observer;
}

void addObserver(Observer** head, Observer* observer) {
    if (*head == NULL) {
        *head = observer;
    } else {
        Observer* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = observer;
    }
}

void notifyObservers(Observer* head, int value) {
    Observer* temp = head;
    while (temp != NULL) {
        temp->update(value);
        temp = temp->next;
    }
}

void observerUpdate(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    setValue(singleton, rand() % 100);
    printf("Singleton value: %d\n", getValue(singleton));

    Observer* head = NULL;
    Observer* observer1 = createObserver(observerUpdate);
    Observer* observer2 = createObserver(observerUpdate);
    addObserver(&head, observer1);
    addObserver(&head, observer2);

    int newValue = rand() % 100;
    setValue(singleton, newValue);
    printf("Updated Singleton value: %d\n", getValue(singleton));
    notifyObservers(head, getValue(singleton));

    return 0;
}