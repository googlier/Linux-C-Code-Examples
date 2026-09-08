#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

Observer* head = NULL;

void addObserver(Observer* observer) {
    observer->next = head;
    head = observer;
}

void removeObserver(Observer* observer) {
    Observer* current = head;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                head = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notifyObservers(int data) {
    Observer* current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void updateData(int data) {
    getInstance()->data = data;
    notifyObservers(data);
}

void observerUpdate(int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Observer observer1 = {NULL, observerUpdate};
    Observer observer2 = {NULL, observerUpdate};
    addObserver(&observer1);
    addObserver(&observer2);

    updateData(42);

    removeObserver(&observer1);

    updateData(99);

    return 0;
}