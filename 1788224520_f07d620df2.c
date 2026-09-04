#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    Singleton(int val) : data(val) {}
};

struct Singleton* Singleton::instance = nullptr;

struct Singleton* getInstance(int val) {
    if (Singleton::instance == nullptr) {
        Singleton::instance = new Singleton(val);
    }
    return Singleton::instance;
}

// Observer Design Pattern
struct Observer {
    virtual void update(int value) = 0;
};

struct Subject {
    int data;
    Observer* observer;

    void setData(int val) {
        data = val;
        if (observer) observer->update(data);
    }

    void attach(Observer* obs) {
        observer = obs;
    }
};

// Strategy Design Pattern
typedef void (*Operation)(int, int);

void add(int a, int b) {
    printf("Result: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Result: %d - %d = %d\n", a, b, a - b);
}

void multiply(int a, int b) {
    printf("Result: %d * %d = %d\n", a, b, a * b);
}

Operation getOperation(int choice) {
    switch (choice) {
        case 1: return add;
        case 2: return subtract;
        case 3: return multiply;
        default: return NULL;
    }
}

int main() {
    srand(time(0));
    int choice = rand() % 3 + 1;

    Observer* observer = getInstance(choice);
    Subject subject;
    subject.attach(observer);

    int a = rand() % 100;
    int b = rand() % 100;
    subject.setData(a);
    subject.setData(b);

    Operation op = getOperation(choice);
    if (op) op(a, b);

    return 0;
}