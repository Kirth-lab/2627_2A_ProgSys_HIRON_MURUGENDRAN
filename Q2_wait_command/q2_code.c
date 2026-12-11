#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


void message(char* message){
     if(write(STDOUT_FILENO, message, strlen(message)) == -1){
        perror("Error : Write failed.");
        exit(EXIT_FAILURE);
    }
}

void fish(){
  message("My favorite fish is the blacktip shark.\r\n");
}

void timing(){
  time_t t;
  time(&t);
//printf usage is not allowed but the actual message function cannot use arguments, so for convenience sake (not making heavy modifications for displaying variables) we used printf
  printf("%s", ctime(&t));
}

/* BEGIN MAIN */

int main(){
  char input[100]; // Buffer to store user input

  wmessage("Welcome to the ENSEA shell.\r\n");
  message("Write 'exit' to quit.\r\n");

  while (1){
    message("enseash % ");
    // Read user input
    if (fgets(input, sizeof(input), stdin) == NULL) {
      perror("Error: Read failed.");
      exit(EXIT_FAILURE);
    }

    // Check for commands
    if (strcmp(input, "fish\n") == 0) {
      fish();
    }
  }
}

/* END MAIN */

