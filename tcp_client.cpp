#include<bits/stdc++.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
using namespace std;

int main(){
    int socket;
    sockaddr_in server_addr;

    server = socket(AF_INET, SOCK_STREAM, 0);

    server_address.sin_famil = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    connect(socket, (struct sockaddr *)&server_address, sizeof(server_address));

    cont char *message = "Hello World";
    send(socket, messages, strlen(message), 0);
    
    char buff[1024];
    read(socket, buff, sizeof(buff));
    cout << buff << endl;
}