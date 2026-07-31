#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<unistd.h>

#define PORT 8086

int main(){

    int server_fd, new_socket;//socket
    struct sockaddr_in address;

    char buffer[1024]={0};//client input
    // char *message="Message from server";
    int addrlen= sizeof(address);

//defining the address

    server_fd= socket(AF_INET, SOCK_STREAM,0);
    address.sin_family=AF_INET;
    address.sin_addr.s_addr= INADDR_ANY;
    address.sin_port= htons(PORT);

    //Bind

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));

    //listen

    listen(server_fd, 3);

    printf("Code is executed till listen and waiting for client on port: %d...\n", PORT);

    //Accept the request to connect and gather the client informations

    new_socket= accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);

    while (1)
{

    //Send message from server
printf("Server:");
    scanf(" %1023[^\n]",buffer);

    
    
    
    if(send(new_socket, buffer, strlen(buffer),0)<=0) break;
    
    int n= read(new_socket, buffer, sizeof(buffer)-1);
    if(n<=0){
        break;
    }
    
    buffer[n]='\0';
    printf("client: %s\n", buffer);

}

    close(new_socket);
    close(server_fd);

    return 0;

}
