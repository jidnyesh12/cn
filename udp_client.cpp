#include<bits/stdc++.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
using namespace std;

int main(){
    int sock;
    sockaddr_in server_address;

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);

    const char *message = "Hello world";
    ssize_t n = sendto(sock, message, strlen(message), 0, (struct sockaddr *)&server_address, sizeof(server_address));

    char buff[1024];
    sockaddr_in recfrom;
    socklen_t len = sizeof(recfrom);
    ssize_t n = recvfrom(sock, buff, sizeof(buff)-1, 0, (struct sockaddr *)&recfrom, &len);

    close(sock);
    return 0;
    
}