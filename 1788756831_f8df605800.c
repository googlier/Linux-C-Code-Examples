#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100

void* malloc_checked(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void reverse_string(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

int main() {
    char* input = malloc_checked(SIZE);
    printf("Enter a string: ");
    fgets(input, SIZE, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
    reverse_string(input);
    printf("Reversed string: %s\n", input);
    free(input);
    return 0;
}