#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
#define MAX_SUBSCRIBERS 10

typedef struct Observer {
    int (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *subscribers;
} Subject;

Subject subject;

int notify_observers(int new_data) {
    Observer *current = subject.subscribers;
    while (current != NULL) {
        current->update(new_data);
        current = current->next;
    }
    return 0;
}

int subscriber1(int new_data) {
    printf("Subscriber 1 received: %d\n", new_data);
    return 0;
}

int subscriber2(int new_data) {
    printf("Subscriber 2 received: %d\n", new_data);
    return 0;
}

void subscribe(Observer *observer) {
    if (subject.subscribers == NULL) {
        subject.subscribers = observer;
    } else {
        Observer *current = subject.subscribers;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void unsubscribe(Observer *observer) {
    if (subject.subscribers == observer) {
        subject.subscribers = observer->next;
    } else {
        Observer *current = subject.subscribers;
        while (current->next != observer) {
            current = current->next;
        }
        current->next = observer->next;
    }
    free(observer);
}

int main() {
    srand(time(NULL));

    Observer *obs1 = (Observer *)malloc(sizeof(Observer));
    obs1->update = subscriber1;
    obs1->next = NULL;

    Observer *obs2 = (Observer *)malloc(sizeof(Observer));
    obs2->update = subscriber2;
    obs2->next = NULL;

    subscribe(obs1);
    subscribe(obs2);

    for (int i = 0; i < 5; i++) {
        subject.data = rand() % 100;
        notify_observers(subject.data);
        sleep(1);
    }

    unsubscribe(obs1);
    unsubscribe(obs2);

    free(obs1);
    free(obs2);

    return 0;
}