#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int value);
} Observer;

void addObserver(Observer **head, void (*update)(int value)) {
    Observer *newObserver = (Observer *)malloc(sizeof(Observer));
    newObserver->next = *head;
    newObserver->update = update;
    *head = newObserver;
}

void notifyObservers(Observer *head, int value) {
    Observer *current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Subject
typedef struct Subject {
    Observer *observers;
    int value;
} Subject;

void setSubjectValue(Subject *subject, int value) {
    subject->value = value;
    notifyObservers(subject->observers, value);
}

// Concrete Subject
Subject subject;

// Concrete Observers
void observer1(int value) {
    printf("Observer 1: %d\n", value);
}

void observer2(int value) {
    printf("Observer 2: %d\n");
}

int main() {
    srand(time(NULL));

    addObserver(&subject.observers, observer1);
    addObserver(&subject.observers, observer2);

    for (int i = 0; i < 5; i++) {
        int randomValue = rand() % 100;
        setSubjectValue(&subject, randomValue);
        sleep(1);
    }

    return 0;
}