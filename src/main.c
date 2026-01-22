#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);
  char *path_env = getenv("PATH");
  char directory[1024];
  if (getcwd(directory, sizeof(directory)) == NULL)
  {
    printf("Não foi possivel achar o diretorio atual, tente abrir novamente");
    return 0;
  }

  // TODO: Uncomment the code below to pass the first stage
  while(true)
  {
    printf("$ ");
    fflush(stdout);

    char input[1024];
    if(fgets(input, sizeof(input), stdin) == NULL)
    {
      printf("\n");
      break;
    }
    usleep(1000);
    input[strcspn(input, "\n")] = '\0';
    char *args[64];
    int i = 0;
    bool comando = false;
    const char *builtins[] = {"exit", "echo", "type", "pwd", "cd" ,NULL};

    args[i] = strtok(input, " ");
    i++;

    if(args[0] == NULL) continue;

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
      continue;;
    }
    if(strcmp(args[0], builtins[2]) == 0) // implementation of type
    {
      bool built = false;
      bool path_command = false;
      for(int i = 0;builtins[i] !=  NULL; i++)
      {
        if(strcmp(builtins[i], args[1]) == 0)
        {
          printf("%s is a shell builtin\n", args[1]);
          built = true;
        }
      }
      if(!built)
      {
        char *path_copy_type = strdup(path_env);
        char *dir = strtok(path_copy_type, ":");
        while(dir != NULL)
        {
          char full_path[1024];
          snprintf(full_path, sizeof(full_path), "%s/%s", dir, args[1]);

          if (access(full_path, X_OK) == 0)
          {
            printf("%s is %s\n", args[1], full_path);
            path_command = true;
            break;
          }
          dir = strtok(NULL, ":");
        }
        free(path_copy_type);
      }
      if(!built && !path_command)
      {
        printf("%s: not found\n", args[1]);
      }
      comando = true;
      continue;
    }
   
    if(strcmp(args[0], builtins[3]) == 0)
    {
      puts(directory);
      comando = true;
    }
    if(strcmp(args[0], builtins[4]) == 0) // implementing cd
    {
      if(args[1] == NULL)
      {
        do
        {
          chdir(getenv("HOME"));
        } while (getcwd(directory, sizeof(directory)) == NULL);
        
      }
      else{
        if(chdir(args[1]) != 0)
        {
          fprintf(stderr, "cd: %s: No such file or directory\n", args[1]);
        }
        else
        {
          if(chdir(args[1]) == 0)
          {
            getcwd(directory, sizeof(directory));
          }
          else
          {
            fprintf(stderr, "cd: %s: No such file or directory\n", args[1]);
          }
        }
      }
      comando = true;
    }

    if(!comando) // runs external processes
    {
      char *path_copy = strdup(path_env);
      char *dir_run = strtok(path_copy, ":");
      while(dir_run != NULL)
      {
        char full_path[1024];
        snprintf(full_path, sizeof(full_path), "%s/%s", dir_run, args[0]);

        if(access(full_path, X_OK) == 0)
        {
          fflush(stdout);
          pid_t pid = fork();

          if(pid < 0){
            perror("fork failed");
          } 
          else if (pid == 0) 
          {
            // PROCESSO FILHO
            if(execvp(args[0], args) == -1)
            {
              perror("execvp failed");
              exit(1);
            }
          } 
          else 
          {
            // PROCESSO PAI espera para não criar processos zumbis
            wait(NULL);
          }
          comando = true;
          break;
        }
        dir_run = strtok(NULL, ":");
      }
      free(path_copy);
    }
    if(!comando) // error message if command is not found
    {
      printf("%s: command not found\n", args[0]);
    }
  }

  return 0;
}
