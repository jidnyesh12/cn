#include<bits/stdc++.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
using namespace std;

int main(){
    int sock;
    sockaddr_in socket_address;
    socklen_t length = sizeof(socket_address);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    socket_address.sin_family = AF_INET;
    socket_address.sin_port = htons(8080);
    socket_address.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr *)&socket_address, sizeof(socket_address));

    cout << "UDP listening on 8080 " << endl;

    char buff[1024];
    ssize_t n = recvfrom(sock, buff, sizeof(buff)-1, 0, (struct sockaddr *)&socket_address, &length);
    cout << "Recived: " << buff << endl;

    sendto(sock, buff, strlen(buff), 0, (struct sockaddr *)&socket_address, length);

    close(sock);

}