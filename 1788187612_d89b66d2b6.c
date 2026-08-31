#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define NUM_CUSTOMERS 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Customer;

void shuffleArray(Customer arr[], int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Customer temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printCustomers(Customer arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Name: %s, Age: %d\n", arr[i].name, arr[i].age);
    }
}

int main() {
    Customer customers[NUM_CUSTOMERS] = {
        {"Alice", 30},
        {"Bob", 25},
        {"Charlie", 35},
        {"David", 40},
        {"Eve", 20}
    };

    shuffleArray(customers, NUM_CUSTOMERS);
    printCustomers(customers, NUM_CUSTOMERS);

    return 0;
}