#include <stdio.h>
#include <stdlib.h>

#define LSH_RL_BUFSIZE 1024

void lsh_loop();
char *lsh_read_line();


int main(int argc, char **argv){

  lsh_loop();
 
  return EXIT_SUCCESS;
}




void lsh_loop(){
  char *line;
  char **args;
  int status;

  do{
    printf("> ");
    line = lsh_read_line();
    args = lsh_read_args(line);
    status = lsh_execute(args);
    
    free(line);
    free(args);
  } while(status);

}

char *lsh_read_line(){
  int bufsize = LSH_RL_BUFSIZE;
  int position = 0;
  int c;
  char *buffer = malloc(sizeof(char) * bufsize);
  if(!buffer){
    printf("lisa-shell: Allocation Error!\n");
    exit(EXIT_FAILURE);
  }

  while(1){
    
    c = getchar();

    if(c == EOF || c == '\n'){
      buffer[position] = '\0';
      return buffer;
    } else{
      buffer[position] = c;
    }
    position++;
    if(position >= bufsize){
      bufsize += LSH_RL_BUFSIZE;
      buffer = realloc(buffer, bufsize);
      if(!buffer){
        printf("lisa-shell: Allocation Error!\n");
        exit(EXIT_FAILURE);
      }
    }
  }
}
