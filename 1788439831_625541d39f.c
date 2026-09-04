#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    void (*greet)(Person*);
} Greeter;

void greetWithHello(Person* person) {
    printf("Hello, my name is %s and I am %d years old.\n", person->name, person->age);
}

void greetWithHi(Person* person) {
    printf("Hi, my name is %s and I am %d years old.\n", person->name, person->age);
}

int main() {
    Person person;
    Greeter greeter;

    strcpy(person.name, "John Doe");
    person.age = 30;

    if (rand() % 2 == 0) {
        greeter.greet = greetWithHello;
    } else {
        greeter.greet = greetWithHi;
    }

    greeter.greet(&person);

    return 0;
}