#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    int age;
} Person;

void sortPersons(Person arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].age > arr[j+1].age) {
                Person temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int n = 5;
    Person people[n];

    for (int i = 0; i < n; i++) {
        people[i].id = i + 1;
        people[i].age = rand() % 100;
    }

    printf("Original array:\n");
    for (int i = 0; i < n; i++) {
        printf("ID: %d, Age: %d\n", people[i].id, people[i].age);
    }

    sortPersons(people, n);

    printf("\nSorted array by age:\n");
    for (int i = 0; i < n; i++) {
        printf("ID: %d, Age: %d\n", people[i].id, people[i].age);
    }

    return 0;
}