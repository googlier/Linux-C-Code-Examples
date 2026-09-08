#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int data;
    Observer* observers;
} Subject;

void add_observer(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify_observers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer) {
        observer->update(subject->data);
        observer = observer->next;
    }
}

// Observer Implementation
void print_data(int data) {
    printf("Data: %d\n", data);
}

Observer* create_observer() {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = print_data;
    observer->next = NULL;
    return observer;
}

// Subject Implementation
Subject* create_subject() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->data = 0;
    subject->observers = NULL;
    return subject;
}

void update_subject(Subject* subject, int data) {
    subject->data = data;
    notify_observers(subject);
}

int main() {
    srand(time(0));
    Subject* subject = create_subject();
    Observer* observer = create_observer();
    add_observer(subject, observer);

    for (int i = 0; i < SIZE; i++) {
        update_subject(subject, rand() % 100);
    }

    free(subject);
    free(observer);
    return 0;
}