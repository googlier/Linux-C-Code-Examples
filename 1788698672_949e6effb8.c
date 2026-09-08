#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void addObserver(Observer **head, Observer *newObserver) {
    if (*head == NULL) {
        *head = newObserver;
    } else {
        Observer *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newObserver;
    }
}

void notifyObservers(Observer *head, int value) {
    Observer *current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Subject class
typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void setSubjectValue(Subject *subject, int newValue) {
    subject->value = newValue;
    notifyObservers(subject->observers, newValue);
}

// Concrete observer
void printValue(int value) {
    printf("New value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observers[SIZE];

    for (int i = 0; i < SIZE; i++) {
        observers[i].update = printValue;
        observers[i].next = NULL;
        addObserver(&subject.observers, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        setSubjectValue(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}