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

    char input[1024];
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';
    char *args[64];
    int i = 0;
    bool comando = false;

    args[i] = strtok(input, " ");
    i++;

    while((args[i] = strtok(NULL, " ")) != NULL)
    {
      i++;
    }

    args[i] = NULL;
    
    if(strcmp(args[0], "exit") == 0)
    {
      return 0;
    }

    if(strcmp(args[0], "echo") == 0)
    {
      for(int j = 1; j < i; j++)
      {
        printf("%s", args[j]);
        if(j < i - 1) printf(" ");
      }
      printf("\n");
      comando = true;
    }
    
    if(!comando)
    {
      printf("%s: command not found\n", args[0]);
    }
  }

  return 0;
}
