#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char name[MAX_STR_LEN];
    int age;
} Person;

Person* createPerson(const char* name, int age) {
    Person* person = (Person*)malloc(sizeof(Person));
    strcpy(person->name, name);
    person->age = age;
    return person;
}

void freePerson(Person* person) {
    free(person);
}

void printPerson(const Person* person) {
    printf("Name: %s, Age: %d\n", person->name, person->age);
}

int main() {
    Person* person = createPerson("John Doe", 30);
    printPerson(person);
    freePerson(person);
    return 0;
}