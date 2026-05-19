#include<stdio.h>
#include<stdlib.h>
#include<strings.h>
#include<arpa/inet.h>
#include<netdb.h>
#include<netinet/in.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<unistd.h>
# define port 8080
# define SA struct sockaddr

void main(){
    int sockfd,connfd;
    struct sockaddr_in server,client;
    sockfd= socket(AF_INET,SOCK_DGRAM,0);
    (sockfd < 0) ? (printf("\n[+]error in socket creation"),exit(0)) :(printf("\nsocket created sucessfully"));
    bzero(&server,sizeof(server));
    server.sin_family= AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);
if(bind(sockfd,(SA*)&server,sizeof(server)) < 0){
    perror("bind");
    exit(0);
}
else{
    printf("\nBinding successful\n");
}    char buffer[50];
    socklen_t clientlen =sizeof(client);
    while(1){
        ((recvfrom(sockfd,buffer,50,0,(SA*)&client,&clientlen)) < 0) ?  printf("\nerror in recieving message") : printf("\nRecieved from client : %s",buffer);
        bzero(buffer,sizeof(buffer));
        printf("\nto client");
        fgets(buffer,sizeof(buffer),stdin);
        ((sendto(sockfd,buffer,50,0,(SA*)&client,clientlen)) < 0) ?   (printf("error i message send")):(printf("Message send "));
    }


}