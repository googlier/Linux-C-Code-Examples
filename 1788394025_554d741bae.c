#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    switch(choice) {
        case 0:
            // Singleton Pattern
            static int instance = 0;
            if(instance == 0) {
                printf("Singleton instance created\n");
                instance = 1;
            } else {
                printf("Singleton instance already exists\n");
            }
            break;
        case 1:
            // Factory Pattern
            int type = rand() % 2;
            if(type == 0) {
                printf("Creating Product A\n");
            } else {
                printf("Creating Product B\n");
            }
            break;
        case 2:
            // Observer Pattern
            int state = rand() % 2;
            if(state == 0) {
                printf("State changed to OFF\n");
            } else {
                printf("State changed to ON\n");
            }
            break;
    }

    return 0;
}