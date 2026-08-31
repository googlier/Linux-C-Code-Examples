#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer *observer, int value);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    if (subject->observers == NULL) {
        subject->observers = observer;
    } else {
        Observer *temp = subject->observers;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = observer;
    }
}

void detach(Subject *subject, Observer *observer) {
    if (subject->observers == observer) {
        subject->observers = observer->next;
    } else {
        Observer *temp = subject->observers;
        while (temp->next != observer && temp->next != NULL) {
            temp = temp->next;
        }
        if (temp->next != NULL) {
            temp->next = observer->next;
        }
    }
}

void notify(Subject *subject) {
    Observer *temp = subject->observers;
    while (temp != NULL) {
        temp->update(temp, subject->value);
        temp = temp->next;
    }
}

void update_value(Observer *observer, int value) {
    printf("Observer received value: %d\n", value);
}

// Problem: Implement a simple counter that notifies observers when its value changes

int main() {
    srand(time(NULL));

    Subject counter = {0, NULL};
    Observer observer1 = {update_value, NULL};
    Observer observer2 = {update_value, NULL};

    attach(&counter, &observer1);
    attach(&counter, &observer2);

    for (int i = 0; i < 10; i++) {
        counter.value = rand() % 100;
        notify(&counter);
        sleep(1);
    }

    detach(&counter, &observer1);
    detach(&counter, &observer2);

    return 0;
}