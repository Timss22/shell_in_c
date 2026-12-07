#include <stdlib.h>
#include <stdio.h>


void lsh_loop(void){
    char *line;
    char **args;
    int status;

    do {
        printf("> ");
        line = lsh_read_line();
        args = lsh_split_line(line);
        status = lsh_execute(args);

        free(line);
        free(args);
    }
    while (status);
}
int LSH_RL_BUFSIZE = 1024;

char lsh_read_line(void){
    int bufsize = LSH_RL_BUFSIZE;
    int position = 0;
    char *buffer = malloc(sizeof(char) * bufsize);
    int c;

    if (!buffer) {
        fprintf(stderr, "lsh: allocation error\n");
        exit(EXIT_FAILURE);
    }
    while(1){
        //read a char
        c = getchar();

        //if we hit EOF, replacee with a null character and return.
        if (c == EOF || c == '\n'){
            buffer[position] = '\0';
            return buffer;
        } else {
            buffer[position] = c;
        }
        position++;

        //if exceeded the buffer, reallocate.
        if (position >= bufsize){
            bufsize += LSH_RL_BUFSIZE;
            buffer = realloc(buffer, bufsize);
            if (!buffer){
                fprintf(stderr, "lsh: a;location error\n");
                exit(EXIT_FAILURE);
            }
        }

    }

}

int main (int argc, char **argv){
    //load config files (initialize)


    //run command loop (interpret)
    lsh_loop();

    //perform any shutdown/cleanup (terminate)


    return EXIT_SUCCESS;
}