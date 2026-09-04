#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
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

// Observer Design Pattern
typedef struct Observer {
    int data;
    struct Observer* next;
    void (*update)(struct Observer*);
} Observer;

void update(Observer* observer) {
    printf("Observer received data: %d\n", observer->data);
}

Observer* createObserver(int data) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->data = data;
    observer->next = NULL;
    observer->update = update;
    return observer;
}

void notifyObservers(Observer* head, int newData) {
    Observer* current = head;
    while (current != NULL) {
        current->data = newData;
        current->update(current);
        current = current->next;
    }
}

// Main Function
int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    printf("Singleton data: %d\n", singleton->data);

    Observer* observer1 = createObserver(data);
    Observer* observer2 = createObserver(data);
    observer1->next = observer2;

    notifyObservers(observer1, data + 10);

    free(singleton);
    free(observer1);
    free(observer2);

    return 0;
}