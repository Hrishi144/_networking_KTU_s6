#include<stdio.h>
#include<string.h>
#include<netdb.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<unistd.h>
# define port 8080
# define SA struct sockaddr
#include<netinet/in.h>
#include<stdlib.h>
#include <arpa/inet.h>


void func(int sockfd){
    char buffer[100];
    for(;;){
        int n = 0;
        bzero(buffer,sizeof(buffer));
         printf("\nTo Server ::-> ");
        while((buffer[n++] = getchar() ) != '\n');
        buffer[n-1] = '\0';
        write(sockfd,buffer,sizeof(buffer));
        read(sockfd,buffer,sizeof(buffer));
         if((strncmp("exit",buffer,4) == 0)){
            printf("[+]exiting !!");
            break;
        }
        printf("\nFrom server:[ %s ]:",buffer);

    }
}

void main(){
    int sockfd;
    struct sockaddr_in serveraddr;
    sockfd = socket(AF_INET,SOCK_STREAM,0);
    if(sockfd < 0){
        printf("\n[+]socket moonjich -_-");
    } else {
        printf("\n[+]socket created ayi ^_^");
    }
    bzero(&serveraddr,sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serveraddr.sin_port = htons(port);
    if((connect(sockfd,(SA*)&serveraddr,sizeof(serveraddr))) < 0){
        printf("\n[+]Connection undakan patunilla -___-");
        exit(0);
    } else 
      printf("\n[+]Connection undakkal sucessfull... (^_^)");
   func(sockfd);
   close(sockfd);
}