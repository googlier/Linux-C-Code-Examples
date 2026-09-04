#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Observer Pattern Implementation
typedef struct Observer {
    int (*update)(int);
    struct Observer* next;
} Observer;

Observer* createObserver(int (*update)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = update;
    observer->next = NULL;
    return observer;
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

void notifyObservers(int newData) {
    Observer* current = head;
    while (current != NULL) {
        current->update(newData);
        current = current->next;
    }
}

int updateObserver(int newData) {
    printf("Observer received new data: %d\n", newData);
    return 0;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Observer* observer1 = createObserver(updateObserver);
    addObserver(observer1);

    Observer* observer2 = createObserver(updateObserver);
    addObserver(observer2);

    notifyObservers(singleton->data);

    free(observer1);
    free(observer2);

    return 0;
}