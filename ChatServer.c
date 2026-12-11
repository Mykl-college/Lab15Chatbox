/********************
*Author: Mikey Johnston
*Desc: Server Side of Chat box
*Compile: gcc -o server ChatServer.c
********************/
/**********************************************
* Filename: TCP Server.c
* Description: Basic TCP comms
* Author: Bob Turney
* Date: 3/7/2024
* Note: gcc -o Server Server.c
* ./Client
* ./Server
***********************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>
// define some constants
#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "192.168.193.167" //"127.0.0.1" $hostname -I
#define BUFLEN 256
#define SERVER_PORT 1234
char line[BUFLEN];
struct sockaddr_in server_addr, client_addr;
int mysock, csock, r, n;
socklen_t len;
int server_init();
void *server_read(void *x);
void *server_write(void *x);

int main (void){
    server_init();
    while (1){ //Try to accept a client request
        printf("server: accepting new connection ...\n");
        len = sizeof(client_addr);
        csock = accept(mysock, (struct sockaddr *)&client_addr, &len);
        if (csock < 0){
            printf("server accept error \n");
        }
        printf("server accepted a client connection from \n");
        //printf("Client: IP= %s port=%d", inet_ntoa(client_addr.sin_addr.s_addr),
        uint16_t tempKill = ntohs(client_addr.sin_port);
        (void)tempKill;
        printf("Client: IP= %s port=%d \n", inet_ntoa(client_addr.sin_addr),
        ntohs(client_addr.sin_port));
        
        pthread_t thread1;
        pthread_t thread2;   
        int x = 0;
        int y = 0;
        pthread_create(&thread1, NULL, &server_write,&x);
        pthread_create(&thread2, NULL, &server_read,&y);
        pthread_join(thread1,NULL);
        pthread_join(thread2,NULL);
    }
    return 0;
}

void *server_read(void *x){
    char ans[MAX];
    while(strcmp(ans,"C: quit")){
    n = read(csock, ans, MAX);
    printf("%s\n", ans);
    }
    return 0;
}
void *server_write(void *x){
    char line[MAX], Sline[MAX];
    while (strcmp(line,"quit")){
    //printf("input a line\n");
    //printf("S: ");
    bzero(line, MAX);
    fgets(line, MAX, stdin);
    
    line[strlen(line)-1] = 0; //remove the \n
    strcpy(Sline,"S: ");
    strcat(Sline,line);
    n = write(csock, Sline, MAX);
    if(n == -1){
        perror("write error");
    }
    if(!strcmp(line,"quit")){
        return 0;
    }
    //printf("S: %s\n", line);
    }
    return 0;
}

int server_init(){
    printf("create stream socket\n");
    mysock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (mysock < 0){
        printf("socket call failed\n");
    }
    printf("fill server address with host IP and Port number\n");
    server_addr.sin_family = AF_INET;
    //inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);
    printf("bind the socket");
    r = bind(mysock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (r<0){
        printf("bind failed\n");
    }
    printf("server is listening ...\n");
    listen(mysock, 5); // queue length of 5
    printf("server init done\n");
    return 0;
}
