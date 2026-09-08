#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

Observer* createObserver(void (*update)(int)) {
    Observer* obs = (Observer*)malloc(sizeof(Observer));
    obs->update = update;
    obs->next = NULL;
    return obs;
}

void addObserver(Observer** head, Observer* obs) {
    if (*head == NULL) {
        *head = obs;
    } else {
        Observer* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = obs;
    }
}

void notifyObservers(Observer* head, int data) {
    while (head != NULL) {
        head->update(data);
        head = head->next;
    }
}

// Usage
void printData(int data) {
    printf("Received data: %d\n", data);
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Observer* observer1 = createObserver(printData);
    Observer* observer2 = createObserver(printData);

    addObserver(&observer1->next, observer2);

    notifyObservers(observer1, singleton->data);

    return 0;
}