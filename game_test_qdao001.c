#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int test_dummy(){
    return EXIT_SUCCESS;
}

int main(int argc, char* argv[]){
    if(argc<=1){
        fprintf(stderr,"test is failed\n");
        exit(EXIT_FAILURE);
    }
    int nb=1;
    if(strcmp("dummy",argv[1])==0){
        nb=test_dummy();
    }else{
        fprintf(stderr,"wrong test name. please try using \"%s\" !\n",argv[1]);
        exit(EXIT_FAILURE);
    }
    if(nb==0){
        fprintf(stderr,"test \"%s\"  successfully run \n",argv[1]);
        exit(EXIT_SUCCESS);
    }
    else{
        fprintf(stderr,"test \"%s\"  failed to run\n",argv[1]);
        exit(EXIT_FAILURE);
    }
    
}