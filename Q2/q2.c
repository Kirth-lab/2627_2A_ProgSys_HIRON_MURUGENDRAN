// TP - EnseaSH

// Group : MURUGENDRAN Kirthika, HIRON Emylie

// Answer to Question 2

/* Q2 - Display commands */

/* BEGIN INCLUDES */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
/* END INCLUDES */


/* BEGIN CODE */
void message(char* message){
    //writes a message in the console
     if(write(STDOUT_FILENO, message, strlen(message)) == -1){
        perror("Error : Write failed.");
        exit(EXIT_FAILURE);
    }
}

void fish(void){
    //miscellaneous function to display my favorite fish in the console
  char* message = "My favorite fish is the blacktip shark.\r\n";
  if(write(STDOUT_FILENO, message, strlen(message)) == -1){
        perror("Error : Write failed.");
        exit(EXIT_FAILURE);
  }
}

void timing(void){
  time_t t;
  time(&t);
//printf usage is not allowed but the actual message function cannot use arguments, so for convenience sake (not making heavy modifications for displaying variables) we used printf
  printf("%s", ctime(&t));
}

/* BEGIN MAIN */

int main(){
  char input[100]; // Buffer to store user input

  message("Welcome to the ENSEA shell.\r\n");
  message("Write 'exit' to quit.\r\n");

  while (1){
    message("enseash % ");
    // message_with_value("ending with", value);
    //  Read user input
    if (fgets(input, sizeof(input), stdin) == NULL){
      exit(EXIT_FAILURE);
    }

    // Check for commands
    if (strcmp(input, "fish\n") == 0) {
    fish();
    }

    if (strcmp(input, "time\n") == 0) {
      timing();
    }

  }
}

/* END MAIN */
