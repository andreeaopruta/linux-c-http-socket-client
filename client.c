#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

int main() {
    // -1 means we don't have a valid socket yet
    int sockfd = -1;
    struct sockaddr_in serv_addr; // server IP and port
    struct hostent *server;       // used to get the real IP from DNS
    
    char *nume_server = "www.yahoo.com";
    int port = 80;                // standard HTTP port
    
    int optiune;
    int conectat = 0;             // 0 = disconnected, 1 = connected

    // ask DNS for the IP of the server
    server = gethostbyname(nume_server);
    if (server == NULL) {
        fprintf(stderr, "Error: Cannot find host %s\n", nume_server);
        return 1;
    }

    // clear the structure just in case
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET; // IPv4

    // copy the IP from DNS to our struct
    bcopy((char *)server->h_addr, (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    
    // convert port to network byte order
    serv_addr.sin_port = htons(port);
    printf("IP address found for %s is %s\n", nume_server, inet_ntoa(serv_addr.sin_addr));

    // main app loop
    while(1) {
        printf("\n--------------------------------\n");
        printf("1. Connect to server\n");
        printf("2. Disconnect from server\n");
        printf("3. Run command GET / HTTP/1.0\n");
        printf("4. Exit application\n");
        printf("--------------------------------\n");
        printf("Enter desired option: ");
        
        if (scanf("%d", &optiune) != 1) {
            while(getchar() != '\n'); // clear buffer if input is not a number
            optiune = 0;
        }

        switch (optiune) {
            case 1: 
                if (conectat == 1) {
                    printf("You are already connected to the server!\n");
                } else {
                    // create TCP socket
                    sockfd = socket(AF_INET, SOCK_STREAM, 0);
                    if (sockfd < 0) {
                        perror("Error creating socket");
                        break;
                    }
                    
                    // try to connect to the server
                    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
                        perror("Error on connect");
                        close(sockfd);
                    } else {
                        printf("Successfully connected to %s\n", nume_server);
                        conectat = 1; 
                    }
                }
                break;

            case 2: 
                if (conectat == 0) {
                    printf("Error: You are not connected to the server\n");
                } else {
                    close(sockfd); // close the socket
                    conectat = 0;
                    printf("Disconnected from server.\n");
                }
                break;

            case 3: 
                if (conectat == 0) {
                    printf("Error: You must connect to the server first\n");
                } else {
                    // raw HTTP GET request
                    char *msg = "GET / HTTP/1.0\r\n\r\n";
                    int len = strlen(msg);
                    
                    // send the request
                    if (send(sockfd, msg, len, 0) < 0) {
                        perror("Error on send");
                    } else {
                        printf("Request sent. Waiting for response...\n\n");
                        
                        FILE *fp = fopen("index.html", "w"); 
                        if (fp == NULL) {
                            perror("Cannot create index.html file");
                        }

                        char buf[6000];
                        int n; 

                        // read the response in chunks until the server closes the connection (n == 0)
                        while ((n = recv(sockfd, buf, sizeof(buf) - 1, 0)) > 0) {
                            // manually add null terminator so printf doesn't read garbage memory
                            buf[n] = '\0'; 
                            
                            printf("%s", buf);
                            
                            // save to file
                            if (fp != NULL) {
                                fprintf(fp, "%s", buf);
                            }

                            memset(buf, 0, sizeof(buf)); // clear buffer for the next chunk
                        }
                        
                        if (fp != NULL) {
                            fclose(fp);
                            printf("\n\nFile index.html has been saved locally.\n");
                        }

                        // check if recv stopped because of an error
                        if (n < 0) {
                            perror("\nRead error");
                        } else {
                            printf("\n\nTransfer complete.\n");
                        }
                    }

                    // HTTP/1.0 is stateless, so we drop the connection after getting the file
                    close(sockfd); 
                    conectat = 0;
                }
                break;

            case 4: 
                printf("Application closed\n");
                if (conectat == 1) {
                    close(sockfd); // cleanup before exit
                }
                return 0;

            default:
                printf("Invalid option. Choose between 1 and 4.\n");
        }
    }

    return 0;
}
