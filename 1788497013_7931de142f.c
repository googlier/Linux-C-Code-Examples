#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char *data;
    int length;
} String;

String create_string(const char *str) {
    String s;
    s.data = strdup(str);
    s.length = strlen(str);
    return s;
}

void free_string(String s) {
    free(s.data);
}

String reverse_string(String s) {
    char *new_data = malloc((s.length + 1) * sizeof(char));
    for (int i = 0; i < s.length; i++) {
        new_data[i] = s.data[s.length - i - 1];
    }
    new_data[s.length] = '\0';
    String new_str = create_string(new_data);
    free(new_data);
    return new_str;
}

int main() {
    srand(time(NULL));
    String input = create_string("Hello, World!");
    String reversed = reverse_string(input);
    printf("Original: %s\n", input.data);
    printf("Reversed: %s\n", reversed.data);
    free_string(input);
    free_string(reversed);
    return 0;
}