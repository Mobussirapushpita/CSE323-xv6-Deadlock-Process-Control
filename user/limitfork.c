#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int i;
  int pid;

  printf("\n=== Fork Limit Recovery Test ===\n");
  printf("This test creates one child, waits for it, then creates the next child.\n\n");

  for(i = 0; i < 5; i++){
    printf("[Test %d] Parent is requesting fork...\n", i);

    pid = fork();

    if(pid < 0){
      printf("[FAILED] fork failed at iteration %d\n", i);
      break;
    }

    if(pid == 0){
      printf("[CHILD] child %d created successfully and exiting.\n", i);
      exit(0);
    } else {
      wait(0);
      printf("[PARENT] child %d collected successfully.\n\n", i);
    }
  }

  printf("=== Test finished successfully ===\n");
  exit(0);
}