#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void attach(Observer** head, Observer* observer) {
    if (*head == NULL) {
        *head = observer;
    } else {
        Observer* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void notify(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Subject
typedef struct Subject {
    Observer* observers;
    int value;
} Subject;

void set_value(Subject* subject, int value) {
    subject->value = value;
    notify(subject->observers, value);
}

// Concrete Observer
void display_value(int value) {
    printf("Current Value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, 0};
    Observer observers[5];

    for (int i = 0; i < 5; i++) {
        observers[i].update = display_value;
        observers[i].next = NULL;
        attach(&subject.observers, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        set_value(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}