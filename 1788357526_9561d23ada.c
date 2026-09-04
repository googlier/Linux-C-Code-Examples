#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database* instance;
    Database() : data(0), instance(NULL) {}
    static Database* getInstance() {
        if (instance == NULL) {
            instance = new Database();
        }
        return instance;
    }
    void setData(int data) {
        this->data = data;
    }
    int getData() {
        return this->data;
    }
};

// Strategy Pattern
typedef void (*Operation)(int, int);

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

void multiply(int a, int b) {
    printf("Result: %d\n", a * b);
}

void divide(int a, int b) {
    if (b != 0) {
        printf("Result: %.2f\n", (float)a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 4;
    int a = rand() % 100;
    int b = rand() % 100;

    Database* db = Database::getInstance();
    db->setData(a);
    int dbData = db->getData();

    Operation operations[] = {add, subtract, multiply, divide};
    operations[choice](dbData, b);

    return 0;
}