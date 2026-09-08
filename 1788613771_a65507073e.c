#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a structure to hold a person's data
typedef struct {
    char name[100];
    int age;
} Person;

// Define a function to create a new person
Person* createPerson(const char* name, int age) {
    Person* person = (Person*)malloc(sizeof(Person));
    strcpy(person->name, name);
    person->age = age;
    return person;
}

// Define a function to print a person's data
void printPerson(Person* person) {
    printf("Name: %s, Age: %d\n", person->name, person->age);
}

// Define a function to free a person's memory
void freePerson(Person* person) {
    free(person);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a random person
    int age = rand() % 100;
    Person* person = createPerson("Random Person", age);

    // Print the person's data
    printPerson(person);

    // Free the person's memory
    freePerson(person);

    return 0;
}