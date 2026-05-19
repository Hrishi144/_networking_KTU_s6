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
    if(argc < 2){
        printf("[+] Insufficiant number of command line arguement");
        exit(0);
    }
    int sockfd;
    struct sockaddr_in serveraddr,clientaddr;
    sockfd = socket(AF_INET,SOCK_DGRAM,0);
    if(sockfd < 0){
        printf("\n[+]socket creation failed");
    } else {
        printf("\n[+]socket creation sucessfull");
    }
    bzero(&serveraddr,sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(atoi(argv[1]));

    if((bind(sockfd,(SA*)&serveraddr,sizeof(serveraddr))) < 0){
        printf("\n[+]Binding failed");
    } else {
        printf("\n[+] Binding Sucessfull.");
    }
    char buffer[100];
    socklen_t clientlen = sizeof(clientaddr);
    while(1){
        bzero(buffer,sizeof(buffer));
        if((recvfrom(sockfd,buffer,100,0,(SA*)&clientaddr,&clientlen)) < 0){
            printf("\n[+]Error in recieving message");
        } else {
         printf("\nMessage [ %s ]",buffer);
         if(strncmp("exit",buffer,4) == 0){
            break;
         }
         }
         printf("[+]To client ::->");
         fgets(buffer,100,stdin);
         if((sendto(sockfd,buffer,100,0,(SA*)&clientaddr,clientlen)) < 0){
            printf("[+]Error in sending message");
         }
    }
    return 0;
 }