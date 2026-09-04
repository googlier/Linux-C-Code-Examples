#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Interface
typedef void (*ObserverFunc)(int);

// Subject Structure
typedef struct {
    ObserverFunc observer;
    int data;
} Subject;

// Function to set observer
void set_observer(Subject *subject, ObserverFunc observer) {
    subject->observer = observer;
}

// Function to update data and notify observer
void update_data(Subject *subject, int new_data) {
    subject->data = new_data;
    if (subject->observer) {
        subject->observer(subject->data);
    }
}

// Concrete Observer
void concrete_observer(int data) {
    printf("Received data: %d\n", data);
}

int main() {
    srand(time(0));

    Subject subject;
    set_observer(&subject, concrete_observer);

    for (int i = 0; i < 5; i++) {
        update_data(&subject, rand() % 100);
        sleep(1); // Sleep for 1 second
    }

    return 0;
}