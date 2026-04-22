/* TCP Binary-Decimal Client (Loop) */

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

struct sockaddr_in serv_addr;

int skfd, r, w;

unsigned short serv_port = 25020;
char serv_ip[] = "127.0.0.1";

char buff[128];

int main()
{
    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(serv_port);
    inet_aton(serv_ip, &serv_addr.sin_addr);

    skfd = socket(AF_INET, SOCK_STREAM, 0);
    
    if(connect(skfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Connection failed!\n");
        return 1;
    }
    
    printf("Connected to server.\n");

    while(1)
    {
        printf("\n1. Binary → Decimal\n2. Decimal → Binary\nType 'exit' to quit\n");

        printf("Enter choice or exit: ");
        fgets(buff, 128, stdin);

        // remove newline
        buff[strcspn(buff, "\n")] = 0;

        if(strcmp(buff, "exit") == 0)
        {
            write(skfd, buff, strlen(buff));
            break;
        }

        int choice = atoi(buff);

        char num[64];
        printf("Enter number: ");
        fgets(num, 64, stdin);
        num[strcspn(num, "\n")] = 0;

        sprintf(buff, "%d %s", choice, num);

        write(skfd, buff, strlen(buff));

        r = read(skfd, buff, 128);
        
        if(r <= 0)
        {
            printf("Connection lost!\n");
            break;
        }
        
        buff[r] = '\0';
        printf("Result: %s\n", buff);
    }

    printf("Disconnected.\n");
    close(skfd);
}