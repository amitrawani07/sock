#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<string.h>
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

struct sockaddr_in serv_addr, cli_addr;
int listenfd, connfd, r, w;
unsigned short serv_port = 25020;
char serv_ip[] = "127.0.0.1";
char buff[128];

int main()
{
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(serv_port);
    inet_aton(serv_ip, &serv_addr.sin_addr);

    printf("\nTCP BODMAS SERVER (bc-powered).\n");

    if((listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0){
        printf("\nSERVER ERROR: Cannot create socket.\n");
        exit(1);
    }

    int opt = 1;
    setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if((bind(listenfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr))) < 0){
        printf("\nSERVER ERROR: Cannot bind.\n");
        close(listenfd);
        exit(1);
    }

    if((listen(listenfd, 5)) < 0){
        printf("\nSERVER ERROR: Cannot listen.\n");
        close(listenfd);
        exit(1);
    }

    socklen_t cli_addr_len = sizeof(cli_addr);

    for(;;){
        printf("\nSERVER: Listening for clients...\n");

        if((connfd = accept(listenfd, (struct sockaddr*)&cli_addr, &cli_addr_len)) < 0){
            printf("\nSERVER ERROR: Cannot accept.\n");
            continue; // don't exit, try next client
        }

        printf("\nSERVER: Connection from client %s accepted.\n", inet_ntoa(cli_addr.sin_addr));

        while(1){
            // Read expression from client
            r = read(connfd, buff, sizeof(buff) - 1);
            if(r <= 0){
                printf("\nSERVER: Client disconnected.\n");
                close(connfd);
                break;
            }

            buff[r] = '\0';
            buff[strcspn(buff, "\n")] = '\0'; // strip newline

            printf("\nSERVER: Expression received: %s\n", buff);

            // Client typed exit
            if(strcmp(buff, "exit") == 0){
                printf("\nSERVER: Client requested exit. Waiting for new client...\n");
                close(connfd);
                break;
            }

            // Use bc to evaluate BODMAS expression
            char bc_cmd[256];
            snprintf(bc_cmd, sizeof(bc_cmd), "echo 'scale=4; %s' | bc 2>&1", buff);

            FILE *fp = popen(bc_cmd, "r");
            if(fp == NULL){
                snprintf(buff, sizeof(buff), "ERROR: Cannot run bc");
                write(connfd, buff, strlen(buff) + 1);
                continue;
            }

            char result[128];
            if(fgets(result, sizeof(result), fp) == NULL){
                snprintf(buff, sizeof(buff), "ERROR: No result from bc");
            } else {
                result[strcspn(result, "\n")] = '\0'; // strip newline
                snprintf(buff, sizeof(buff), "Result: %s", result);
            }
            pclose(fp);

            printf("SERVER: Sending result: %s\n", buff);

            w = write(connfd, buff, strlen(buff) + 1);
            if(w < 0){
                printf("SERVER ERROR: Cannot send result.\n");
            }
        }

    } // for ends
} // main ends