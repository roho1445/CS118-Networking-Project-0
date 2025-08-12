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

   /* Construct server address */
   struct sockaddr_in serveraddr;
   serveraddr.sin_family = AF_INET; // use IPv4
   if(strcmp(argv[1], "localhost") == 0)
      serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
   else
      serveraddr.sin_addr.s_addr = inet_addr(argv[1]);
   

   // Set sending port
   int SEND_PORT = atoi(argv[2]);
   serveraddr.sin_port = htons(SEND_PORT); // Big endian

   /* Create buffer to store incoming data */
   int BUF_SIZE = 1024;
   char server_buf[BUF_SIZE];
   socklen_t serversize = sizeof(socklen_t); // Temp buffer for recvfrom API

   /* While Loop to listen to server response */
   for(;;)
   {
      memset(server_buf, 0, BUF_SIZE);
      /* Listen for response from server */
      int bytes_recvd = recvfrom(sockfd, server_buf, BUF_SIZE, 
                              // socket  store data  how much
                                 0, (struct sockaddr*) &serveraddr, 
                                 &serversize);
      // Execution will stop here until `BUF_SIZE` is read or termination/error
      // Error if bytes_recvd < 0 :(
      if (bytes_recvd > 0) 
         write(STDOUT_FILENO, server_buf, bytes_recvd);
      

      /* Send data to server */
      //char client_buf[] = "Hello world!";
      memset(server_buf, 0, BUF_SIZE);
      int bytes_read = read(STDIN_FILENO, server_buf, BUF_SIZE);
      if (bytes_read > 0)
      {
         int did_send = sendto(sockfd, server_buf, bytes_read, 
                           // socket  send data   how much to send
                              0, (struct sockaddr*) &serveraddr, 
                           // flags   where to send
                              sizeof(serveraddr));
         if (did_send < 0) return errno;
      }

   }

    /* You're done! Terminate the connection */     
    close(sockfd);
    return 0;
}
