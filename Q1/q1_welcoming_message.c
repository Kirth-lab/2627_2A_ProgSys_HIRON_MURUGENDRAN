// TP - EnseaSH

// Group : MURUGENDRAN Kirthika, HIRON Emylie

// Answer to Question 1 

/* Q1 - Write a welcoming message */


/* 
During the TD, when we compile a C file, a file named "./a.out" was created, 
and then we had to tap "./a.out" to execute the file.
Maybe, we have to rename it ?
*/ 


/* BEGIN INCLUDES */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

/* END INCLUDES */


/* BEGIN CODE */
void welcoming_message(char* message){

    // Testing if the message can be written in the shell
    // 
     if(write(STDOUT_FILENO, message, strlen(message)) == -1){
        perror("Error : Write failed.");
        exit(EXIT_FAILURE);
    }
}


/* END CODE */

/* BEGIN MAIN */

int main(){ 

    welcoming_message("Welcome to the ENSEA shell.\r\n");
    welcoming_message("Write 'exit' to quit.\r\n");
    welcoming_message("enseash % \r\n");

    input_exit();

    exit(EXIT_SUCCESS);
}

/* END MAIN */