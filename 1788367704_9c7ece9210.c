#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int choice = rand() % 3 + 1;
    if (choice == 1) {
        printf("Problem: Implement a singly linked list and write a function to reverse it.\n");
        // Implement singly linked list and reverse function here
    } else if (choice == 2) {
        printf("Problem: Implement a stack using an array and write a function to check if it is balanced.\n");
        // Implement stack and check balance function here
    } else {
        printf("Problem: Implement a simple calculator that can perform addition, subtraction, multiplication, and division.\n");
        // Implement calculator here
    }
    return 0;
}