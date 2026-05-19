#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<netdb.h>
# define MAX 80
# define PORT 8080
#define SA struct sockaddr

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
int main(){
    int sockfd,connfd,len;
    struct sockaddr_in servaddr,cli;
    sockfd = socket(AF_INET,SOCK_STREAM,0);

    if(sockfd == -1){
        printf("socket creation failed");
        exit(0);
    } else 
      printf("Socket created sucessfully");

    bzero(&servaddr,sizeof(servaddr));
    servaddr.sin_family =AF_INET;
    servaddr.sin_addr.s_addr=htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if ((bind(sockfd,(SA*)&servaddr,sizeof(servaddr)))!=0){
        printf("Socket bind failed..\n");
        exit(0);
    } else {
        printf("socket bind sucessfull....\n");
    }
    if((listen(sockfd,5)) != 0){
        printf("Listen failed>>>>>\n");
        exit(0);
    } else {
        printf("Server listening");
    }
    len = sizeof(cli);
    if( (connfd =accept(sockfd,(SA*)&cli,&len)) <0){
        printf("server accept failed...\n");
    } else 
      printf("server accepted the client...\n");

      func(connfd);
      close(sockfd);
    
}