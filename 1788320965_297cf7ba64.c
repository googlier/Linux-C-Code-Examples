#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = ARRAY_SIZE;
        initialized = 1;
    }
    return &instance;
}

// Observer pattern
typedef struct Observer Observer;
struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

void addObserver(Observer** head, void (*update)(Observer*, int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(current, value);
        current = current->next;
    }
}

// Concrete Observer
void printValue(Observer* observer, int value) {
    printf("Value: %d\n", value);
}

int main() {
    Singleton* singleton = getSingletonInstance();
    Observer* observers = NULL;

    addObserver(&observers, printValue);

    for (int i = 0; i < singleton->count; i++) {
        notifyObservers(observers, singleton->data[i]);
    }

    Observer* current = observers;
    while (current != NULL) {
        Observer* next = current->next;
        free(current);
        current = next;
    }

    return 0;
}