#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Observer Pattern
typedef struct Observer {
    int value;
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer) {
        observer->value = subject->data;
        observer = observer->next;
    }
}

// Problem: Generate an array of random numbers and notify observers when the array is updated

int main() {
    srand(time(NULL));
    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    Observer observers[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        observers[i].value = 0;
        attach(&subject, &observers[i]);
    }

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
        subject.data = i + 1;
        notify(&subject);
        printf("Array[%d] = %d, Observer Values: ", i, array[i]);
        Observer *observer = subject.observers;
        while (observer) {
            printf("%d ", observer->value);
            observer = observer->next;
        }
        printf("\n");
    }

    return 0;
}