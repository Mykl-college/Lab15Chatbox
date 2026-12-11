/********************
*Author: Mikey Johnston
*Desc: Client Side of Chat box
*Compile: gcc -o client ChatClient.c
********************/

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
#define SERVER_IP "127.0.0.1"//"192.168.24.27" //"127.0.0.1" $hostname -I
#define BUFLEN 256
#define SERVER_PORT 1234
char line[BUFLEN];
struct sockaddr_in server_addr;
int sock, r, n;
int client_init();
void *client_read(void *x);
void *client_write(void *x);

int main (void){
    client_init();
    /*while (strcmp(line,"quit")){ // processing loop
        printf("input a line\n");
        bzero(line, MAX);
        fgets(line, MAX, stdin);
        line[strlen(line)-1] = 0; //remove the \n
        n = write(sock, line, MAX);
        if(n == -1){
            perror("write error");
        }
        printf("client wrote %s\n", line);
        n = read(sock, ans, MAX);
        printf("client read %s\n", ans);
    }*/
    pthread_t thread1;
    pthread_t thread2;   
    int x = 0;
    int y = 0;
    pthread_create(&thread1, NULL, &client_write,&x);
    pthread_create(&thread2, NULL, &client_read,&y);
    pthread_join(thread1,NULL);
    pthread_join(thread2,NULL);
    
    return 0;
}

void *client_read(void *x){
    char ans[MAX];
    while(strcmp(ans,"S: quit")){
    n = read(sock, ans, MAX);
    printf("%s\n", ans);
    }
    return 0;
}
void *client_write(void *x){
    char line[MAX], Cline[MAX];
    while (strcmp(line,"quit")){
    //printf("input a line\n");
    //printf("C: ");
    bzero(line, MAX);
    fgets(line, MAX, stdin);
    
    line[strlen(line)-1] = 0; //remove the \n
    strcpy(Cline,"C: ");
    strcat(Cline,line);
    n = write(sock, Cline, MAX);
    if(n == -1){
        perror("write error");
    }
    if(!strcmp(line,"quit")){
        return 0;
    }
    //printf("C: %s\n", line);
    }
    return 0;
}

int client_init(){
    printf("create stream socket\n");
    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0){
        printf("socket call failed\n");
    }
    printf("fill server address with host IP and Port number\n");
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
    //server_addr.sin_addr.s_addr = htonl(INADDR_ANY);//**********
    server_addr.sin_port = htons(SERVER_PORT);
    printf("connect to server");
    r = connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (r<0){
        printf("connect failed\n");
    }
    printf("connected ok ...\n");
    printf("client init done\n");
    return 0;
}