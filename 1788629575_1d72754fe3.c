#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char* name;
    int age;
} Person;

Person* create_person(const char* name, int age) {
    Person* person = (Person*)malloc(sizeof(Person));
    person->name = strdup(name);
    person->age = age;
    return person;
}

void destroy_person(Person* person) {
    free(person->name);
    free(person);
}

void display_person(const Person* person) {
    printf("Name: %s, Age: %d\n", person->name, person->age);
}

int main() {
    Person* person = create_person("John Doe", 30);
    display_person(person);
    destroy_person(person);
    return 0;
}