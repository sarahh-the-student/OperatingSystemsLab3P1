// C program to demonstrate use of fork() and pipe() 
#include<stdio.h> 
#include<stdlib.h> 
#include<unistd.h> 
#include<sys/types.h> 
#include<string.h> 
#include<sys/wait.h> 
  
int main() 
{ 
    // We use two pipes 
    // First pipe to send input string from parent 
    // Second pipe to send concatenated string from child 
  
    int fd1[2];  // Used to store two ends of first pipe 
    int fd2[2];  // Used to store two ends of second pipe 
  
    char fixed_str1[] = "howard.edu"; 
    char fixed_str2[] = "gobison.org";
    char input_str[100]; 
    pid_t p; 
  
    if (pipe(fd1)==-1) 
    { 
        fprintf(stderr, "Pipe Failed" ); 
        return 1; 
    } 
    if (pipe(fd2)==-1) 
    { 
        fprintf(stderr, "Pipe Failed" ); 
        return 1; 
    } 
  
    printf("Enter a string to concatenate:");
    scanf("%s", input_str); 
    p = fork(); 
  
    if (p < 0) 
    { 
        fprintf(stderr, "fork Failed" ); 
        return 1; 
    } 
  
    // Parent process (P1)
    else if (p > 0) 
    { 
        char buffer[200];
        close(fd1[0]);  // Close reading end of pipes 

        close(fd2[1]);
  
        // Write input string and close writing end of first 
        // pipe. 
        write(fd1[1], input_str, strlen(input_str)+1); 
        
        read(fd2[0], buffer, sizeof(buffer));
        strcat(buffer, fixed_str2);
        printf("Output : %s\n", buffer);
        
        close(fd1[1]); // Close writing end of pipe
        close(fd2[0]); // Close reading end of second pipe
 
        wait(NULL); 
  

    } 
  
    // child process 
    else
    { 
      char received_str[200];
      char second_input[100];

      close(fd1[1]); // close writing end of p1
      close(fd2[0]); // close reading end of p2
  
        // Read a string using first pipe 
        read(fd[0], received_str, sizeof(received_str));
        strcat(received_str, fixed_str1);
  
         // Print the intermediate result as specified in the example.
        printf("Other string is: %s\n", fixed_str1);
        printf("Output : %s\n", received_str);

        // Prompt for and read the second input string from the user.
        printf("Input : "); // NEW: Child prompts for a second input string.
        scanf("%s", second_input); // NEW: Child reads the second input.

        // Append the second input string.
        strcat(received_str, second_input); // NEW: Child appends the second input to the string.

        // Write the fully concatenated string back to the parent process.
        write(fd2[1], received_str, strlen(received_str) + 1); // NEW: Child writes the modified string back to the parent via the second pipe.

        // Close the remaining pipe ends.
        close(fd1[0]);
        close(fd2[1]); // NEW: Close the writing end of the second pipe after use.

        // Terminate the child process.
        exit(0);
    } 
} 