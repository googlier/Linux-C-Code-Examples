#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        count++;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    int id;
    void (*update)(Observer*);
    Observer* next;
};

struct Subject {
    Observer* head;
    void (*attach)(Subject*, Observer*);
    void (*detach)(Subject*, Observer*);
    void (*notify)(Subject*);
};

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->head;
    Observer* prev = NULL;

    if (current == observer) {
        subject->head = current->next;
        return;
    }

    while (current != NULL && current != observer) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) return;

    prev->next = current->next;
}

void notify(Subject* subject) {
    Observer* current = subject->head;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

void update(Observer* observer) {
    printf("Observer %d received update\n", observer->id);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL};
    Observer observers[5];

    for (int i = 0; i < 5; i++) {
        observers[i].id = i + 1;
        observers[i].update = update;
        attach(&subject, &observers[i]);
    }

    Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton data: %d\n", singleton->data);

    notify(&subject);

    return 0;
}