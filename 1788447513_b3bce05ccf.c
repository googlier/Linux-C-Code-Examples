#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Observer design pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

Observer* createObserver(void (*update)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = update;
    observer->next = NULL;
    return observer;
}

void addObserver(Observer** head, void (*update)(int)) {
    Observer* newObserver = createObserver(update);
    if (*head == NULL) {
        *head = newObserver;
    } else {
        Observer* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newObserver;
    }
}

void notifyObservers(Observer* head, int data) {
    Observer* current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

// Subject design pattern
typedef struct Subject {
    int data;
    Observer* observers;
} Subject;

void attach(Subject* subject, void (*update)(int)) {
    addObserver(&subject->observers, update);
}

void detach(Subject* subject, void (*update)(int)) {
    Observer* current = subject->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current->update == update) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void setData(Subject* subject, int data) {
    subject->data = data;
    notifyObservers(subject->observers, data);
}

// Main function
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton data: %d\n", singleton->data);

    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    attach(&subject, (void (*)(int))printf);

    setData(&subject, rand() % 100);
    setData(&subject, rand() % 100);

    detach(&subject, (void (*)(int))printf);

    setData(&subject, rand() % 100);

    return 0;
}