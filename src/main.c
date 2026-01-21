#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  // TODO: Uncomment the code below to pass the first stage
  while(true)
  {
    printf("$ ");
    fflush(stdout);

    char command[1024];
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = '\0';

    if(strcmp(command, "exit") == 0)
    {
      return 0;
    }
    
    printf("%s: command not found\n", command);
  }

  return 0;
}
