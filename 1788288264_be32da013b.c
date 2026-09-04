#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (!instance.instance) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    void (*update)(int);
    struct Observer* next;
} Observer;

Observer* head = NULL;

void addObserver(int id, void (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->id = id;
    newObserver->update = update;
    newObserver->next = head;
    head = newObserver;
}

void notifyObservers(int newData) {
    Observer* current = head;
    while (current) {
        current->update(newData);
        current = current->next;
    }
}

void updateObserver(int id, int newData) {
    Observer* current = head;
    while (current) {
        if (current->id == id) {
            current->update(newData);
            break;
        }
        current = current->next;
    }
}

// Main function
int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    addObserver(1, [](int newData) { printf("Observer 1 updated with data: %d\n", newData); });
    addObserver(2, [](int newData) { printf("Observer 2 updated with data: %d\n", newData); });

    notifyObservers(singleton->data);

    singleton->data = rand() % 100;
    printf("Singleton data updated to: %d\n", singleton->data);
    notifyObservers(singleton->data);

    updateObserver(1, 999);
    notifyObservers(999);

    return 0;
}