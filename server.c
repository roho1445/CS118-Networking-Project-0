#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
   /* Create socket */
   int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
                     // use IPv4  use UDP

   //Make socket and stdin non-blocking
   int flags = fcntl(sockfd, F_GETFL);
   flags |= O_NONBLOCK;
   fcntl(sockfd, F_SETFL, flags);
   fcntl(STDIN_FILENO, F_SETFL, flags);

   /* Construct our address */
    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET; // use IPv4
    servaddr.sin_addr.s_addr = INADDR_ANY; // accept all connections
                            // same as inet_addr("0.0.0.0") 
                                     // "Address string to network bytes"

    // Set receiving port
    int PORT = atoi(argv[1]);
    servaddr.sin_port = htons(PORT); // Big endian

    /* Let operating system know about our config */
    int did_bind = bind(sockfd, (struct sockaddr*) &servaddr, 
                        sizeof(servaddr));
    // Error if did_bind < 0 :(
    if (did_bind < 0) return errno;

    /* Create buffer to store incoming data */
    int BUF_SIZE = 1024;
    char client_buf[BUF_SIZE];
    struct sockaddr_in clientaddr; // Same information, but about client
    socklen_t clientsize = sizeof(clientaddr);

    /* Listen for data from clients - infinite loop */
    for(;;)
    {
      memset(client_buf, 0, BUF_SIZE);
      int bytes_recvd = recvfrom(sockfd, client_buf, BUF_SIZE, 
                              // socket  store data  how much
                                 0, (struct sockaddr*) &clientaddr, 
                                 &clientsize);
      // Execution will stop here until `BUF_SIZE` is read or termination/error
      if (bytes_recvd <= 0) continue;

      /* Inspect data from client */
      char* client_ip = inet_ntoa(clientaddr.sin_addr);
                     // "Network bytes to address string"
      int client_port = ntohs(clientaddr.sin_port); // Little endian
      // Print out data
      write(STDOUT_FILENO, client_buf, bytes_recvd);

      /* Send data back to client */
      //char server_buf[] = "Hello world!";
      memset(client_buf, 0, BUF_SIZE);
      int bytes_read = read(STDIN_FILENO, client_buf, BUF_SIZE);
      if(bytes_read > 0)
      {
         int did_send = sendto(sockfd, client_buf, bytes_read, 
                           // socket  send data   how much to send
                              0, (struct sockaddr*) &clientaddr, 
                           // flags   where to send
                              sizeof(clientaddr));
         if (did_send < 0) return errno;
      }
    }

    /* You're done! Terminate the connection */     
    close(sockfd);
    return 0;
}