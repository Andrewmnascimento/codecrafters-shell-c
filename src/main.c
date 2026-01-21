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
    const char *builtins[] = {"exit", "echo", "type", "pwd", NULL};

    args[i] = strtok(input, " ");
    i++;

    while((args[i] = strtok(NULL, " ")) != NULL)
    {
      i++;
    }

    args[i] = NULL;
    
    if(strcmp(args[0], builtins[0]) == 0) // implementation of exit
    {
      return 0;
    }

    if(strcmp(args[0], builtins[1]) == 0) // implementation of echo
    {
      for(int j = 1; j < i; j++)
      {
        printf("%s", args[j]);
        if(j < i - 1) printf(" ");
      }
      printf("\n");
      comando = true;
    }
    if(strcmp(args[0], builtins[2]) == 0) // implementation of type
    {
      bool built = false;
      for(int i = 0;builtins[i] !=  NULL; i++)
      {
        if(strcmp(builtins[i], args[1]) == 0)
        {
          printf("%s é um comando interno do shell");
          built = true;
        }
      }
      if(!built)
      {
        printf("%s: not found", args[1]);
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
