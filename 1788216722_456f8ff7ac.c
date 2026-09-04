#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Observer Pattern Implementation
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

Observer* createObserver(void (*updateFunc)(int)) {
    Observer* obs = (Observer*)malloc(sizeof(Observer));
    obs->update = updateFunc;
    obs->next = NULL;
    return obs;
}

void addObserver(Observer** head, Observer* newObs) {
    if (*head == NULL) {
        *head = newObs;
    } else {
        Observer* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newObs;
    }
}

void notifyObservers(Observer* head, int value) {
    Observer* temp = head;
    while (temp != NULL) {
        temp->update(value);
        temp = temp->next;
    }
}

void updateDisplay(int value) {
    printf("Display updated with value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    Observer* observer1 = createObserver(updateDisplay);
    Observer* observer2 = createObserver(updateDisplay);

    addObserver(&observer1, observer2);

    notifyObservers(observer1, singleton->data);

    free(singleton);
    free(observer1);
    free(observer2);

    return 0;
}