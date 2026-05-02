#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int pid;

  printf("\n=============================================\n");
  printf(" Feature 1: Process Lifetime Deadlock Tracker\n");
  printf("=============================================\n");

  printf("\nCreating a child process that waits for Lock A...\n");

  pid = fork();

  if(pid < 0){
    printf("fork failed\n");
    exit(1);
  }

  if(pid == 0){
    printf("Child process started. It will wait for Lock A.\n");
    fakewaitlocka(80);
    printf("Child process finished waiting.\n");
    exit(0);
  }

  pause(10);
  printf("\nInitial process monitoring table:\n");
  deadlockinfo();

  pause(55);
  printf("\nAfter waiting long enough to cross threshold:\n");
  deadlockinfo();

  wait(0);

  printf("\nAfter child process finishes:\n");
  deadlockinfo();

  printf("\nDemo completed successfully.\n");

  exit(0);
}