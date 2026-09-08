#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
struct Observer {
    int value;
    Observer* next;
};

typedef struct {
    Observer* head;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void notifyObservers(Subject* subject, int value) {
    Observer* current = subject->head;
    while (current != NULL) {
        current->value = value;
        current = current->next;
    }
}

// Main function
int main() {
    srand(time(NULL));

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    Subject subject;
    subject.head = NULL;

    Observer observer1;
    Observer observer2;

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    int max_value = array[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (array[i] > max_value) {
            max_value = array[i];
            notifyObservers(&subject, max_value);
        }
    }

    printf("Max value: %d\n", max_value);

    return 0;
}