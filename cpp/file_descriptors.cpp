#include<unistd.h>
#include<fcntl.h>
#include<iostream>

using namespace std;

int main(){
    for(int i =0 ; i< 5 ; i++){
        int fd = fcntl(i, F_GETFD);
        cout << "FD " << i << " -> " << (fd != -1 ? "OPEN" : "CLOSED") << endl;
    }
}