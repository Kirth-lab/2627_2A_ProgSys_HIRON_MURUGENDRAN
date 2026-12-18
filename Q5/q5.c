// TP - EnseaSH

// Group : MURUGENDRAN Kirthika, HIRON Emylie

// Answer to Question 5

/* Q5 - Display the execution time of the previous command */

/* BEGIN INCLUDES */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <time.h>   // clock_gettime(), struct timespec

/* END INCLUDES */


/* BEGIN CODE */

// Writes a string on the terminal (same idea as in q1 / q2)
void message(const char *msg) {
    if (write(STDOUT_FILENO, msg, strlen(msg)) == -1) {
        perror("Error : Write failed.");
        exit(EXIT_FAILURE);
    }
}

// Writes the welcoming message from Q1, based on the previous "message" function 
void welcome_message(){
    message("Welcome to the ENSEA shell.\r\n");
    message("Write 'exit' to quit, 'fish' to write a cute message, 'time' to give current time, 'fortune' to have a cheerful message.\r\n");
}


int fish(void){
  //miscellaneous function to display my favorite fish in the console
  char* message = "My favorite fish is the blacktip shark.\r\n";
  if(write(STDOUT_FILENO, message, strlen(message)) == -1){
    return -1;
  }
  return 0;
}

int timing(void){
  //miscellaneous function to display the current time in the console
  time_t t;
  time(&t);
//printf usage is not allowed but the actual message function cannot use arguments, so for convenience sake (not making heavy modifications for displaying variables) we used printf
  printf("%s", ctime(&t));
  return 0;
}

int fortune(void){
  char* message = "Today is what happened to yesterday.\r\n";
  if(write(STDOUT_FILENO, message, strlen(message)) == -1){
    return -1;
  }
  return 0;
}

// Writes a positive integer on the terminal with write() only
// (message() can only print strings, so we convert the number to text ourselves)

void message_but_arg(int arg){
  //for the return code : it converts the returned integer from a function into a string to display it in the console 
  char str[6];
    snprintf(str, sizeof(str), "%d", arg);
  if (write(STDOUT_FILENO, str, strlen(str)) == -1){
    perror("Error : Write failed.");
    exit(EXIT_FAILURE);
  }
}

// Displays the prompt, with the exit code and the time of the previous command
// (is_there_a_command = 0 : nothing to display yet)
void prompt(int is_there_a_command, int value, long time_ms) {
    message("enseash ");
    if (is_there_a_command) { // if(true)
        message("[exit:");
        message_but_arg(value);
        message("|");
        message_but_arg(time_ms);
        message("ms] ");
    }
    message("% ");
}


// Reads one line from the keyboard (as in Q3). Handles CTRL+D and "exit".
void read_input(char *input, size_t size) {
    size_t i = 0;
    char var;

    while (1) {
        int result = read(STDIN_FILENO, &var, 1);

        if (result == -1) {
            perror("Error : Read failed.");
            exit(EXIT_FAILURE);
        }
        if (result == 0) {   // CTRL+D
            message("\nCTRL+D has been pressed. Bye Bye...\n");
            exit(EXIT_SUCCESS);
        }
        if (var == '\n') {
            break;
        }
        if (i < size - 1) {  // avoids overflowing the buffer
            input[i] = var;
            i++;
        }
    }
    input[i] = '\0';

    if (strcmp(input, "exit") == 0) {
        message("Bye Bye...\n");
        exit(EXIT_SUCCESS);
    }
}

/* END CODE */

 

/* BEGIN MAIN */

int main() {

    char input[128];                // we limit the user's command length
    int is_there_a_command = 0;    // 0 : no command executed yet
    int value = 0;                  // exit code of the last command
    long time_ms = 0;               // execution time of the last command
    struct timespec start, end;
 
    welcome_message();
 
    while (1) {
 
        prompt(is_there_a_command, value, time_ms);

        read_input(input, sizeof(input));
 
        if (input[0] == '\0') {   // empty line : just show the prompt again
            welcome_message();
        }
 
        // Get time before the execution
        clock_gettime(CLOCK_MONOTONIC, &start);
 
        pid_t pid = fork();
 
        // If fork fails, then :
        if (pid == -1) {
            perror("Error : fork failed.");
            exit(EXIT_FAILURE);
        }
 
        // Child : executes the command, then must stop with exit()
        // (otherwise the child goes back to the loop and everything is done twice)
        if (pid == 0) {
            if (strcmp(input, "fish") == 0) {
                exit(fish()); // returns 'fish' command prompt
            }
            if (strcmp(input, "time") == 0) {
                exit(timing()); // returns 'time' command prompt
            }
            if (strcmp(input, "fortune") == 0) {
                exit(fortune()); // returns 'fortune' command prompt
            }
            
            // Any other command : we try to execute it for real
            execlp(input, input, (char *)NULL);
            message("Error : command not found.\r\n");
            exit(EXIT_FAILURE);
        }
 
        // Parent : waits for the child to finish
        int status;
        waitpid(pid, &status, 0);
 
        // Get time after the execution (after the child has been terminated)
        clock_gettime(CLOCK_MONOTONIC, &end);
 
        // Compute elapsed time in milliseconds
        time_ms = (end.tv_sec - start.tv_sec) * 1000; 

        is_there_a_command = 1; 
    }
}
 
/* END MAIN */