#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory pattern
typedef struct {
    void (*create)(int);
} Factory;

void factory_create(int data) {
    printf("Creating object with data: %d\n", data);
}

Factory factory = {factory_create};

// Observer pattern
typedef struct Observer Observer;
struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

void observer_update(Observer* observer, int data) {
    printf("Observer received data: %d\n", data);
}

void observer_add(Observer* observer, Observer* new_observer) {
    while (observer->next != NULL) {
        observer = observer->next;
    }
    observer->next = new_observer;
    new_observer->next = NULL;
}

// Subject pattern
typedef struct {
    Observer* observers;
} Subject;

void subject_attach(Subject* subject, Observer* observer) {
    observer_add(subject->observers, observer);
}

void subject_notify(Subject* subject, int data) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, data);
        observer = observer->next;
    }
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL};
    Observer observers[SIZE];
    for (int i = 0; i < SIZE; i++) {
        observers[i].update = observer_update;
        subject_attach(&subject, &observers[i]);
    }

    int data = rand() % 100;
    factory.create(data);
    subject_notify(&subject, data);

    return 0;
}