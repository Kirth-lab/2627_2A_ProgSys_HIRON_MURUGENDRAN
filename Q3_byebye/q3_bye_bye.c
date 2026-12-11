// TP - EnseaSH

// Group : MURUGENDRAN Kirthika, HIRON Emylie

// Answer to Question 3

/* Q3 - Write a byebye message */

/* BEGIN INCLUDES */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

/* END INCLUDES */


/* BEGIN CODE */


// If the user enters "exit" command, then this function will return "Bye Bye" 
void input_exit(char* input, size_t size){

    // "input" is the user's command
    // "size" is the lenght of the user's command

    size_t i = 0; // index to read characters in "input"
    char var; // variable that stocks what "read" reads in the file descriptor (it's a buffer)
      

    write(STDOUT_FILENO, "enseash % ", sizeof("enseash % ") - 1); // prints "enseash %", as printf() doesn't work for the "%" symbol

    while (1) {

        int result = read(STDIN_FILENO, &var, 1); // reads user's input "STDIN_FILENO" (keyboard), one by one, in order to have full matching
        
        // If reading fails, then : 
        if (result == -1) {
            perror("Error : Read failed.");
            exit(EXIT_FAILURE);
        }

        // End of File if every character has been read => read() returns 0 
        // If the user presses CTRL+D, then : 
        if (result == 0) { // End of File 
            write(STDOUT_FILENO, "CTRL+D has been pressed. Bye Bye...\n", sizeof("CTRL+D has been pressed. Bye Bye...\n") - 1);
            exit(EXIT_SUCCESS);
        }

        // If user enters "Enter" button, then the program stops : 
        if (var == '\n') {
            break;
        }

    input[i] = var; // "var" takes what the shell has read regarding the IF test functions above
    i++;
    }

    input[i] = '\0'; // this forces to have nothing at the end of the input command, no spaces especially

    // If the shell recognises that "exit" has been written by the user, and "exit" has been indented in "input", then :
    if (strcmp(input, "exit") == 0) { // strcmp verifies if the input and "exit" matches
        write(STDOUT_FILENO, "Bye Bye...\n", sizeof("Bye Bye...\n") - 1);
        exit(EXIT_SUCCESS);
    }
}

/* END CODE */

/* BEGIN MAIN */

int main() {

    char input[128];  // fixes the maximum length of the user's command
    int ctrl_d_read; 
 
    while (1) { 
        input_exit(input, sizeof(input));
    }
}

/* END MAIN */

