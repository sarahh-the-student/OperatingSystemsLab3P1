/*pipes_processes3.c*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

/**
 * Executes the command "cat scores | grep 28 | sort ". 
 The parent process is cat
 The child process is grep 
 The grandchild process is sort
 */

int main(int argc, char *argv[])
{
  // Ensures user enters an argument
  if (argc < 2) {
      fprintf(stderr, "Usage: %s <grep argument>\n", argv[0]);
      return 1;
  }

  int pipe1[2]; // Pipe connecting cat ->grep
  int pipe2[2]; // Pipe connecting grep -> sort

  int pid1, pid2;

  char *cat_args[] = {"cat", "scores", NULL};
  char *grep_args[] = {"grep", argv[1], NULL};
  char *sort_args[] = {"sort", NULL};

  // creating two pipes and error handling
  if (pipe(pipe1) == -1 || pipe(pipe2) == -1){
      perror("Pipes Failed"); 
      return 1; 
  }

  pid1 = fork();

  if (pid1 < 0)
  {
    perror("Fork error");
    return 1;
  }

  if (pid1 == 0)
  {
    // child process 1 (grep process)
    pid2 = fork();

    if (pid2 < 0) 
    {
      perror("Fork error");
      return 1;
    }

    if (pid2 == 0)
    {

      // grandchild process 2 (sort process)

      // Step 1: redirect reading from screen input (stdin) to read end of pipe 2
      if (dup2(pipe2[0], 0) == -1){
        perror("dup2 failed to duplicate read end of pipe 2");
        exit(1);
      }
      
      // Step 2: close original pipe (read end) after duplicating
      close(pipe2[0]);
        
      // Step 3 :close unused pipe ends
      close(pipe2[1]);
      close(pipe1[0]);
      close(pipe1[1]);

      // Step 4: execute sort
      execvp("sort", sort_args);
      perror("execvp sort failed");
      exit(1);
    }
    else 
    {
      // Back to child process (grep process)

      // Step 1: read from pipe 1 and redirect
      if (dup2(pipe1[0], 0) == -1){
        perror("dup2 failed to duplicate read end of pipe 1");
        exit(1);
      }
      close(pipe1[0]);

      // Step 2: redirect writing from stdout to pipe2
      if (dup2(pipe2[1], 1) == -1) {
        perror("dup2 failed to duplicate write end of pipe 2");
        exit(1);
      }
      close(pipe2[1]);

      // Step 3: close all other pipes
      close(pipe1[1]);
      close(pipe2[0]);

      // Step 4: execute grep
      execvp("grep", grep_args);
      perror("execvp grep failed");
      exit(1);
    }
  }
  else
  {
    // Back to parent process (CAT process)

    // Step 1: redirect stdout to write end of pipe 1
    if (dup2(pipe1[1], 1) == -1){
      perror("dup2 failed to duplicate write end of pipe 1");
      exit(1);
    }
    close(pipe1[1]);

    // Step 2: close all unused pipes
    close(pipe1[0]);
    close(pipe2[0]);
    close(pipe2[1]);

    // Step 3: execute cat without wait() for child proceses.
    // As this is a quick-and-dirty program, the parent process ends.
    execvp("cat", cat_args);
    perror("execvp cat failed");
    exit(1);
  }
  return 0;
}