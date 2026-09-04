#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    int id;
    struct Observer* next;
    void (*update)(struct Observer*);
} Observer;

void updateObserver(Observer* observer) {
    printf("Observer %d updated\n", observer->id);
}

void addObserver(Observer* observer) {
    static Observer* head = NULL;
    static Observer* tail = NULL;
    if (head == NULL) {
        head = tail = observer;
    } else {
        tail->next = observer;
        tail = observer;
    }
}

void notifyObservers() {
    Observer* current = head;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton1 = getInstance(10);
    Singleton* singleton2 = getInstance(20);
    printf("Singleton1 data: %d\n", singleton1->data);
    printf("Singleton2 data: %d\n", singleton2->data);

    // Observer Pattern Usage
    Observer observer1 = {1, NULL, updateObserver};
    Observer observer2 = {2, NULL, updateObserver};

    addObserver(&observer1);
    addObserver(&observer2);

    notifyObservers();

    return 0;
}