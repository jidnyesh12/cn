#include<bits/stdc++.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
using namespace std;

int main(){
    int client_socket, server_socket;
    sockaddr_in client_address, server_address;
    socklen_t client_lenth;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_address.sin_famil = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    listen(server_socket, 5);

    cout << "Server listnig on port 8080 " << endl;

    client_lenth = sizeof(client_address);
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_lenth);

    char buff[1024];
    read(client_socket, buff, sizeof(buff)-1);
    cout << buff << endl;

    send(client_socket, buff, strlen(buff), 0);
    close(client_socket);
    close(server_socket);
    return 0;
}