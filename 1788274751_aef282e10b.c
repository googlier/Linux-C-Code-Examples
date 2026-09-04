#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*, int*);
} Observer;

typedef struct Subject {
    int data;
    Observer* head;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void notify(Subject* subject) {
    Observer* current = subject->head;
    while (current) {
        current->update(current, &subject->data);
        current = current->next;
    }
}

// Concrete observer
void displayObserver(Observer* observer, int* data) {
    printf("Display: %d\n", *data);
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.data = 0;
    subject.head = NULL;

    Observer display = {NULL, displayObserver};
    attach(&subject, &display);

    for (int i = 0; i < SIZE; i++) {
        subject.data = rand() % 100;
        notify(&subject);
    }

    return 0;
}