#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(char*);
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

void notifyObservers(Observer *head, char *message) {
    Observer *current = head;
    while (current != NULL) {
        current->update(message);
        current = current->next;
    }
}

// Subject
typedef struct Subject {
    Observer *observers;
    char message[MAX_STR_LEN];
} Subject;

void initSubject(Subject *subject) {
    subject->observers = NULL;
    strcpy(subject->message, "");
}

void setMessage(Subject *subject, char *newMessage) {
    strcpy(subject->message, newMessage);
    notifyObservers(subject->observers, subject->message);
}

// Concrete Observer
void updateObserver(char *message) {
    printf("Received message: %s\n", message);
}

int main() {
    Subject subject;
    initSubject(&subject);

    Observer observer1 = {NULL, updateObserver};
    Observer observer2 = {NULL, updateObserver};

    addObserver(&subject.observers, &observer1);
    addObserver(&subject.observers, &observer2);

    setMessage(&subject, "Hello Observers!");
    setMessage(&subject, "Goodbye Observers!");

    return 0;
}