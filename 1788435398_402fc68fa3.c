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
    struct Observer* next;
    void (*update)(int);
} Observer;

void addObserver(Observer** head, Observer* newObserver) {
    if (*head == NULL) {
        *head = newObserver;
        newObserver->next = NULL;
    } else {
        Observer* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newObserver;
        newObserver->next = NULL;
    }
}

void notifyObservers(Observer* head, int value) {
    while (head != NULL) {
        head->update(value);
        head = head->next;
    }
}

// Subject Interface
typedef struct Subject {
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* subject, Observer* observer) {
    addObserver((Observer**)&subject, observer);
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = (Observer*)subject;
    Observer* previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject = (Subject*)current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    notifyObservers((Observer*)subject, rand() % 100);
}

// Main Program
int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Observer observer1 = {NULL, printf};
    Observer observer2 = {NULL, printf};

    Subject subject = {attach, detach, notify};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    notify(&subject);

    detach(&subject, &observer1);

    notify(&subject);

    return 0;
}