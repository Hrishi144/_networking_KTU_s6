#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<netdb.h>
#define MAX 80
# define SA struct sockaddr
#define port 8080
void func(int connfd){
    char buff[MAX];
    int n;
    for(;;) {
        bzero(buff,MAX);
        read(connfd,buff,sizeof(buff));
         if(strncmp("exit",buff,4)==0) {
            printf("EXITING!!!!.....\n");
            break;
        }
        printf("From client :%s\t To client : ",buff);
        bzero(buff,MAX);
        n=0;
        while((buff[n++] = getchar()) != '\n');
        write(connfd,buff,sizeof(buff));
       
    }
}


void main(){
    int sockfd,connfd;
    struct sockaddr_in server,client;
    sockfd = socket(AF_INET,SOCK_STREAM,0);
    if(sockfd < 0){
        printf("\n[+]Error in socket creation");
    } else {
        printf("\n[+]Socket sucessfully created");
    }
    bzero(&server,sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    if(bind(sockfd,(SA*)&server,sizeof(server)) < 0){
        printf("\n[+]error in binding");
    } else {
        printf("\n[+]Binding Sucessfull");
    }
    if((listen(sockfd,5)) < 0){
        printf("\n[+]Listen failed");
    } else {
        printf("\n[+]Listen sucessfull");
    }

    socklen_t clilen = sizeof(client);
    if((connfd = accept(sockfd,(SA*)&client,&clilen)) < 0){
        printf("\n[+]error in accepting connection");
    }else {
        printf("\n[+]connection established");
    }
    func(connfd);
    close(sockfd);
    close(connfd);
}