#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<string.h>
#include<netdb.h>
# define SA struct sockaddr
#define port 8080

int main(int argc,char * argv[]){
    (argc < 2)? (printf("Insufficiant arguement"),exit(0)) : printf("all set");
    int sockfd;
    struct sockaddr_in server,client;
    sockfd = socket(AF_INET,SOCK_DGRAM,0);
    (sockfd < 0) ? (printf("\nerror in socket creation"),exit(0)) : (printf("\nsocket creation sucessfull"));
    bzero(&server,sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_port=htons(port);
    
    char buffer[50];
    socklen_t  serverlen = sizeof(server);
    while(1){
        printf("Enter the text");
        fgets(buffer,sizeof(buffer),stdin);
        ((sendto(sockfd,buffer,50,0,(SA*)&server,serverlen)) < 0) ? (printf("Error in sending message")) : printf("Message send");
        bzero(buffer,sizeof(buffer));
        ((recvfrom(sockfd,buffer,50,0,(SA*)&server,&serverlen)) < 0 ) ?  printf("error in recieving") :printf("Recieved message : %s",buffer) ;

    }

} 