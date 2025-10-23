#include <stdio.h>
#include <unistd.h>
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
  
  int pipe1[2]; // Pipe connecting cat ->grep
  int pipe2[2]; // Pipe connecting grep -> sort

  int pid1, pid2;

  char *cat_args[] = {"cat", "scores", NULL};
  char *grep_args[] = {"grep", argv[1], NULL};
  char *sort_args[] = {"sort", NULL};

  // creating two pipes and error handling
  if (pipe(pipe1) == -1 || pipe(pipe2) == -1){
      fprintf(stderr, "Pipes Failed" ); 
      return 1; 
  }

  pid1 = fork();

  if (pid1 < 0)
  {
    fprintf(stderr, "Fork error");
    return 1;
  }

  if (pid1 == 0)
  {
    // child process 1 (grep process)
    pid2 = fork();

    if (pid2 < 0) 
    {
      fprintf(stderr, "Fork error");
      return 1;
    }

    if (pid2 == 0)
    {

      // grandchild process 2 (sort process)

      // redirect reading from screen input (stdin) to read end of pipe 2
      dup2(pipe2[0], 0);
        
      // close unused pipe ends
      close(pipe2[1]);
      close(pipe1[0]);
      close(pipe1[1]);
      close(pipe2[0]);

      // execute sort
      execvp("sort", sort_args);
    }
    else 
    {
      // Back to child process 1

      // read from pipe 1 and write in pipe 2

      // redirect reading from stdin to pipe 1
      dup2(pipe1[0], 0);

      // redirect writing from stdout to pipe2
      dup2(pipe2[1], 1);

      close(pipe1[1]);
      close(pipe2[0]);
      close(pipe1[0]);
      close(pipe2[1]);
      // execute grep
      execvp("grep", grep_args);
    }
  }
  else
  {
    // Back to parent process (CAT process)

    // redirect stdout to write end of pipe 1
    dup2(pipe1[1], 1);

    // close all pipes
    close(pipe1[0]);
    close(pipe1[1]);
    close(pipe2[0]);
    close(pipe2[1]);

    // execute cat
    execvp("cat", cat_args);
  }
  return 0;
}