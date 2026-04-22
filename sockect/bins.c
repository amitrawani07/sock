/* TCP Binary-Decimal Server (Multi-client sequential) */

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

struct sockaddr_in serv_addr, cli_addr;

int listenfd, connfd, r, cli_len;

unsigned short serv_port = 25020;
char serv_ip[] = "127.0.0.1";

char buff[128];

int binaryToDecimal(char *bin)
{
    int dec = 0, base = 1;
    for(int i = strlen(bin)-1; i >= 0; i--)
    {
        if(bin[i] == '1') dec += base;
        base *= 2;
    }
    return dec;
}

void decimalToBinary(int num, char *res)
{
    int i = 0;
    while(num > 0)
    {
        res[i++] = (num % 2) + '0';
        num /= 2;
    }
    res[i] = '\0';

    for(int j=0; j<i/2; j++)
    {
        char t = res[j];
        res[j] = res[i-j-1];
        res[i-j-1] = t;
    }
}

int main()
{
    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(serv_port);
    inet_aton(serv_ip, &serv_addr.sin_addr);

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    bind(listenfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    listen(listenfd, 5);

    cli_len = sizeof(cli_addr);

    printf("\nSERVER STARTED...\n");

    while(1)   // 🔥 outer loop (wait for clients forever)
    {
        printf("\nWaiting for client...\n");

        connfd = accept(listenfd, (struct sockaddr*)&cli_addr, &cli_len);

        printf("Client connected: %s\n", inet_ntoa(cli_addr.sin_addr));

        while(1)   // 🔥 inner loop (handle one client)
        {
            
            bzero(buff, 128);
            r = read(connfd, buff, 128);
            if(r <= 0) break;

            buff[r] = '\0';

            if(strcmp(buff, "exit") == 0)
            {
                printf("Client exited.\n");
                break;
            }

            int choice;
            char num[64], result[128];

            sscanf(buff, "%d %s", &choice, num);

            if(choice == 1)
            {
                int dec = binaryToDecimal(num);
                sprintf(result, "Decimal: %d", dec);
            }
            else if(choice == 2)
            {
                int n = atoi(num);
                char bin[64];
                decimalToBinary(n, bin);
                sprintf(result, "Binary: %s", bin);
            }
            else
            {
                strcpy(result, "Invalid choice");
            }

            printf("Processed: %s\n", result);

            if(write(connfd, result, strlen(result)) < 0)
            {
                printf("Write failed!\n");
                break;
            }
        }

        close(connfd);   // 🔥 client disconnected
        printf("Connection closed. Waiting for next client...\n");
    }

    close(listenfd);
}