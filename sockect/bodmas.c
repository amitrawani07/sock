#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<string.h>
#include<stdlib.h>
#include<stdio.h>
#include<unistd.h>

struct sockaddr_in serv_addr;
int skfd, r, w;
unsigned short serv_port = 25020;
char serv_ip[] = "127.0.0.1";
char rbuff[128];
char sbuff[128];

int main()
{
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(serv_port);
    inet_aton(serv_ip, &serv_addr.sin_addr);

    printf("\nTCP BODMAS CLIENT.\n");

    if((skfd = socket(AF_INET, SOCK_STREAM, 0)) < 0){
        printf("\nCLIENT ERROR: Cannot create socket.\n");
        exit(1);
    }

    if((connect(skfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr))) < 0){
        printf("\nCLIENT ERROR: Cannot connect to server.\n");
        close(skfd);
        exit(1);
    }

    printf("\nCLIENT: Connected to server.\n");
    printf("Enter BODMAS expression (e.g: 2+3*4, (2+3)*4/2) or 'exit' to quit:\n");

    while(1){
        printf("\nExpression: ");
        fgets(sbuff, sizeof(sbuff), stdin);
        sbuff[strcspn(sbuff, "\n")] = '\0'; // strip newline

        // Send to server
        w = write(skfd, sbuff, strlen(sbuff) + 1);
        if(w < 0){
            printf("\nCLIENT ERROR: Cannot send.\n");
            close(skfd);
            exit(1);
        }

        // If client typed exit, close and quit
        if(strcmp(sbuff, "exit") == 0){
            printf("\nCLIENT: Exiting...\n");
            close(skfd);
            exit(0);
        }

        // Receive result from server
        r = read(skfd, rbuff, sizeof(rbuff) - 1);
        if(r <= 0){
            printf("\nCLIENT: Server closed connection.\n");
            close(skfd);
            exit(1);
        }

        rbuff[r] = '\0';
        printf("\nCLIENT: %s\n", rbuff);
    }

    close(skfd);
    exit(0);
}