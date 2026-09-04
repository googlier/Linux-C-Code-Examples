#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Pattern
struct Observer {
    void (*update)(int);
    struct Observer* next;
};

void display(int data) {
    printf("Data: %d\n", data);
}

struct Observer* createObserver(void (*update)(int)) {
    struct Observer* observer = (struct Observer*)malloc(sizeof(struct Observer));
    observer->update = update;
    observer->next = NULL;
    return observer;
}

void addObserver(struct Observer** head, struct Observer* observer) {
    if (*head == NULL) {
        *head = observer;
    } else {
        struct Observer* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = observer;
    }
}

void notifyObservers(struct Observer* head, int data) {
    struct Observer* temp = head;
    while (temp != NULL) {
        temp->update(data);
        temp = temp->next;
    }
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    struct Observer* observer1 = createObserver(display);
    struct Observer* observer2 = createObserver(display);

    addObserver(&observer1, observer2);

    int newData = rand() % 100;
    notifyObservers(observer1, newData);

    return 0;
}