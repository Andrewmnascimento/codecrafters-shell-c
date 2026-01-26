#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <sys/wait.h>

#define TOK_BUFSIZE 64
#define TOK_DELIM " \t\r\n\a"

const char *builtins[] = {"exit", "echo", "type", "pwd", "cd" ,NULL};

char** parser(char* line, int* positions);

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);
  char *path_env = getenv("PATH");
  char directory[1024];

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
    int* position_pointer = malloc(sizeof(int));
    char **args = parser(input, position_pointer);
    bool comando = false;
    int position = *position_pointer;
    free(position_pointer);


    if(strcmp(args[0], builtins[0]) == 0) // implementation of exit
    {
      return 0;
    }

    if(strcmp(args[0], builtins[1]) == 0) // implementation of echo
    {
      for(int j = 1; j < position; j++)
      {
        printf("%s", args[j]);
        if(j < position - 1) printf(" ");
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
      getcwd(directory, sizeof(directory));
      puts(directory);
      comando = true;
    }
    if(strcmp(args[0], builtins[4]) == 0) // implementing cd
    {
      if(args[1] == NULL || strcmp(args[1], "~") == 0)
      {
        chdir(getenv("HOME"));
      }
      else{
        if(args[1][0] == '~')
        {
          int tamanho = strlen(args[1]) + strlen(getenv("HOME"));
          char* new_path = malloc(tamanho);
          args[1][0] = ' ';
          for(int i = 1, n = strlen(args[1]); i <= n; i++)
          {
            args[1][i - 1] = args[1][i];
          }
          snprintf(new_path, tamanho, "%s%s", getenv("HOME"), args[1]);
          args[1] = new_path;
        }
        else if(strncmp(args[1], "..", 2) == 0)
        {
          getcwd(directory, sizeof(directory));
          char temp_path[1024];
          strcpy(temp_path, directory);
          
          int i = 0;
          while(i < strlen(args[1]))
          {
            if(args[1][i] == '.' && args[1][i+1] == '.' && (args[1][i+2] == '/' || args[1][i+2] == '\0'))
            {
              char* last_slash = strrchr(temp_path, '/');
              if(last_slash != NULL && last_slash != temp_path)
              {
                *last_slash = '\0';
              }
              else if(last_slash == temp_path)
              {
                temp_path[1] = '\0';
              }
              i += 2;
              if(args[1][i] == '/') i++;
            }
            else
            {
              break;
            }
          }
          
          if(i < strlen(args[1]) && args[1][i] != '\0')
          {
            strcat(temp_path, "/");
            strcat(temp_path, &args[1][i]);
          }
          
          strcpy(directory, temp_path);
          args[1] = directory;
        }
        else if (args[1][0] == '.')
        {
          getcwd(directory, sizeof(directory));
          int tamanho = strlen(args[1]) + strlen(directory);
          char* new_path = malloc(tamanho);
          args[1][0] = ' ';
          for(int i = 1, n = strlen(args[1]); i <= n; i++)
          {
            args[1][i - 1] = args[1][i];
          }
          snprintf(new_path, tamanho, "%s%s", getenv("HOME"), args[1]);
          args[1] = new_path;
        }
        else
        {
          
        }
        
        if(chdir(args[1]) != 0)
        {
          fprintf(stderr, "cd: %s: No such file or directory\n", args[1]);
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

char** parser(char* line, int* positions)
{
  int bufsize = TOK_BUFSIZE; //  size of the tokens
  int position = 0; 
  char**tokens = malloc(bufsize * sizeof(char*)); // creating the token array
  char* ptr = line; // creating a new variable to the command 

  if(!tokens) // alocation error of token array
  {
    fprintf(stderr, "Erro de Alocação\n");
    exit(EXIT_FAILURE);
  }

  while(*ptr) // while ptr is not NULL
  {
    while(*ptr && strchr(TOK_DELIM, *ptr)) ptr++; // skipping the blank spaces in the start of the command 
    if(*ptr == '\0') break; // if the command is finished '\0' this break the program

    if(*ptr == '"' || *ptr == '\'')
    {
      char quote = *ptr++; // save the quote tyoe
      tokens[position++] = ptr; // start the token

      while (*ptr && *ptr != quote) ptr++; // search for the next quote

      if(*ptr == quote)
      {
        *ptr = '\0'; // close the token
        ptr++; // skip to the next char
      }
    }
    else
    {
      // common token
      tokens[position++] = ptr; // start a new token
      while(*ptr && !strchr(TOK_DELIM, *ptr)) ptr++; // goes to the next char while is different of TOK_DELIM

      if(*ptr)
      {
        *ptr = '\0'; // closes the token
        ptr++;
      }
    }

    if(position >= bufsize)
    {
      bufsize += TOK_BUFSIZE; // add more space for bufsize
      tokens = realloc(tokens, bufsize * sizeof(char *)); // realloc the tokens array
      if(!tokens) // treat error of reallocing
      {
        fprintf(stderr, "Erro de Realocação\n");
        exit(EXIT_FAILURE);
      }
    }
  }

  tokens[position] = NULL;
  *positions = position;
  return tokens;
}
