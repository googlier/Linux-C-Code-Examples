#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int data;
    Observer* observers;
} Subject;

void Subject_addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void Subject_update(Subject* subject, int newData) {
    subject->data = newData;
    Observer* observer = subject->observers;
    while (observer) {
        observer->update(observer, newData);
        observer = observer->next;
    }
}

void Observer_update(Observer* observer, int data) {
    printf("Data updated to: %d\n", data);
}

// Problem: Create a program that updates a counter and notifies observers when the counter reaches a multiple of 5

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};

    Observer observer1 = {Observer_update, NULL};
    Observer observer2 = {Observer_update, NULL};

    Subject_addObserver(&subject, &observer1);
    Subject_addObserver(&subject, &observer2);

    for (int i = 0; i < 20; i++) {
        int newData = rand() % 10;
        printf("Adding data: %d\n", newData);
        Subject_update(&subject, newData);
        if (subject.data % 5 == 0) {
            printf("Counter reached multiple of 5\n");
        }
    }

    return 0;
}