#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

#define MAX_INPUT 256

int main() {
    char name[] = "Kevin Bell";
    char input[MAX_INPUT];
    int fd;

    // Print your name
    printf("My name is %s\n", name);

    // Open the file bob.txt
    fd = open("bob.txt", O_CREATE | O_WRONLY);
    if (fd < 0) {
        printf("Error opening bob.txt\n");
        exit(1);
    }

    // Ask the user to enter a string
    printf("Please enter a string to save: ");
    gets(input, sizeof(input)); // Read input from the user

    // Save the entered string to the file
    write(fd, input, strlen(input)); // Write the input to the file
    close(fd); // Close the file

    printf("String saved to bob.txt\n");
    exit(0); // Exit the program
}

