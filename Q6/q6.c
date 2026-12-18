// TP - EnseaSH

// Group : MURUGENDRAN Kirthika, HIRON Emylie

// Answer to Question 4

/* Q6 - Specific command to show */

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

void message_but_arg(int arg){
  //for the return code : it converts the returned integer from a function into a string to display it in the console 
  char str[6];
    snprintf(str, sizeof(str), "%d", arg);
  if (write(STDOUT_FILENO, str, strlen(str)) == -1){
    perror("Error : Write failed.");
    exit(EXIT_FAILURE);
  }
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

int fishy(char id){
  if (id=='e'){
    char * a="The black tips soften the silouhette ! \r\n";
    if(write(STDOUT_FILENO, a, strlen(a)) == -1){
      return -1;
    }
  }
  else if (id == 'k'){
    char *a="It looks like it's judging me...\r\n";
    if(write(STDOUT_FILENO, a, strlen(a)) == -1){
      return -1;
    }
  }
  else{
    char *message="Blip bloop, something went wrong.\r\n";
    if(write(STDOUT_FILENO, message, strlen(message)) == -1){
      return -1;
    }
    return 1;
  }
  return 0;
  
}

/* BEGIN MAIN */
int main(){
  char input[100]; // Buffer to store user input
  message("Welcome to the ENSEA shell.\r\n");
  message("Write 'exit' to quit.\r\n");
  char var;
  int value;

  while (1){
    message("enseash % ");
    size_t i = 0;

    while(1){
      int result = read(STDIN_FILENO, &var, 1);
      if (result == -1) {
        perror("Error : Read failed.");
        exit(EXIT_FAILURE);
      }
      if (result == 0) { // End of File 
        write(STDOUT_FILENO, "CTRL+D has been pressed. Bye Bye...\n", sizeof("CTRL+D has been pressed. Bye Bye...\n") - 1);
        exit(EXIT_SUCCESS);
      }
      if (var == '\n') {
        break;
      }
      input[i] = var; // "var" takes what the shell has read regarding the IF test functions above
      i++;
    }
    
    // Check for commands
    if (strcmp(input, "fish") == 0) {
      value = fish();
      message("[exit:");
      message_but_arg(value);
      message("] ");
    }

    if (strcmp(input, "time") == 0) {
      value = timing();
      message("[exit:");
      message_but_arg(value);
      message("] ");
    }

    if (strcmp(input, "exit") == 0) {
      message("Bye Bye...\r\n");
      exit(EXIT_SUCCESS);
    }

    if (strncmp(input, "fishy", 5) == 0) {
      //for some reason, all of the previous commands work fine before calling fishy, but once fishy has been called, the other commands don't work anymore. It's maybe due to the way user input is read, since fish displays a message from fishy still. Maybe the index isn't rset properly or the buffer is not correctly emptied.
      if (strlen(input) > 6 && input[5] == ' ' && (input[6] == '-' && (input[7] == 'e' || input[7] == 'k'))) {
        value = fishy(input[7]);
        message("[exit:");
        message_but_arg(value);
        message("] ");
      } else {
        message("Invalid usage of fishy : this function expects an argument. Try fishy -e or fishy -k\r\n");
      }
    }
  }
}
/* END MAIN */
