#include<iostream>
#include<unistd.h>
#include<sys/wait.h>
#include<cstdlib>


using namespace std;



int main(){

    pid_t pid = fork() ;

    if(pid < 0){
        cerr << "Fork Failed!!" << endl;
        return 1;
    }

    if(pid == 0){

        cout << "Child's PID : " << getpid() << ", running exec.... \n";

        char* args[] = { (char*)"ls", (char*)"-la", (char*)"/", NULL };

        execvp("ls", args) ;

        cerr << "Exec Failed \n" ;
        exit(1) ;

    }
    else{
        cout << "Parent's PID : " << getpid() <<  ", child's PID : " << pid << ", waiting for the child.... \n";
        int status;
        waitpid(pid, &status, 0);

        cout << "Child exited with code : " << WEXITSTATUS(status) << endl;
    }

    return 0;



}