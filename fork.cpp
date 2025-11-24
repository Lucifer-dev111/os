#include<iostream>
#include<unistd.h>
#include<sys/wait.h>
#include<cstdlib>

using namespace std;

int main(){
    pid_t pid = fork();
    cout<<"hello"<<endl;
    if(pid<0){
        perror("fork failed");
        exit(EXIT_FAILURE);
    }
    else if(pid == 0){
        cout<<"child pid"<<getpid()<<"parent pid"<<getppid()<<endl;

        char *args[] = {(char*)"/bin/ls" , (char *) "-l" , nullptr};
        execvp(args[0] , args);
    }
    else{
        cout<<"parent pid"<<getpid()<<endl;
        cout<<"hello bio "<<endl;
        wait(nullptr);
        cout<<"child finished so now parent finished"<<endl;
    }
    return 0;
}
