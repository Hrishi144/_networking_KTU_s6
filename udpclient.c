#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<netdb.h>
#include<string.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<unistd.h>
# define SA struct sockaddr
 int main(int argc,char*argv[]){
    if(argc < 3){
        printf("[+] Insufficiant number of command line arguement");
        exit(0);
    }
    int sockfd;
    struct sockaddr_in serveraddr;
    sockfd = socket(AF_INET,SOCK_DGRAM,0);
    if(sockfd < 0){
        printf("\n[+]socket creation failed");
    } else {
        printf("\n[+]socket creation sucessfull");
    }
    bzero(&serveraddr,sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = inet_addr(argv[1]);
    serveraddr.sin_port = htons(atoi(argv[2]));

    char buffer[100];
    socklen_t serverlen = sizeof(serveraddr);
    while(1){
         printf("\n[+]To server ::->");
         fgets(buffer,100,stdin);
         if((sendto(sockfd,buffer,100,0,(SA*)&serveraddr,sizeof(serveraddr))) < 0){
            printf("\n[+]Error in sending message");
         }
         bzero(buffer,sizeof(buffer));
        if((recvfrom(sockfd,buffer,100,0,(SA*)&serveraddr,&serverlen)) < 0){
            printf("\n[+]Error in recieving message");
        } else 
         printf("\nMessage [ %s ]",buffer);
         if(strncmp("exit",buffer,4) == 0){
            break;
         }
        
    }
    return 0;
 }