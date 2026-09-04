#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    struct Singleton* getInstance() {
        if(instance == NULL) {
            instance = (struct Singleton*) malloc(sizeof(struct Singleton));
            instance->data = 0;
        }
        return instance;
    }
    void setData(int d) {
        data = d;
    }
    int getData() {
        return data;
    }
};
struct Singleton* Singleton::instance = NULL;

// Strategy Design Pattern
typedef void (*Operation)(int, int);
void add(int a, int b) {
    printf("Add: %d + %d = %d\n", a, b, a + b);
}
void subtract(int a, int b) {
    printf("Subtract: %d - %d = %d\n", a, b, a - b);
}

// Command Design Pattern
struct Command {
    Operation operation;
    int a, b;
    Command(Operation op, int x, int y) {
        operation = op;
        a = x;
        b = y;
    }
    void execute() {
        operation(a, b);
    }
};

int main() {
    srand(time(NULL));
    int num1 = rand() % 100;
    int num2 = rand() % 100;
    
    struct Singleton* singleton = Singleton::getInstance();
    singleton->setData(num1);
    
    Operation op = (rand() % 2 == 0) ? add : subtract;
    struct Command* command = new Command(op, num1, num2);
    command->execute();
    
    return 0;
}