#include<sys/socket.h>
#include<arpa/inet.h>
#include<string.h>
#include<stdio.h>

#define BUFFERSIZE 1024
#define PORT 5000

int main()
{
  int sock;
  int bind_status, bytes_received, bytes_sent;

  char send_buf[BUFFERSIZE], recv_buf[BUFFERSIZE];

  struct sockaddr_in s_server, s_client;
  int si_len = sizeof(s_client);

  // Creating the socket
  sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
  if(sock < 0)
    {
      printf("Socket creation failed.\n");
    }
  else
    {
      printf("Socket created with descriptor %d\n", sock);
    }

  // Initializing and binding the socket
  s_server.sin_family = AF_INET;
  s_server.sin_port = htons(PORT);
  s_server.sin_addr.s_addr = htonl(INADDR_ANY);

  bind_status = bind(sock, (struct sockaddr*)&s_server, \
		     sizeof(s_server));
  if(bind_status < 0)
    {
      printf("Binding socket failed.\n");
    }
  else
    {
      printf("Binding socket successful.\n");
    }




  // Server wait for a packet
  bytes_received = recvfrom(sock, recv_buf, sizeof(recv_buf), \
		      0, (struct sockaddr*)&s_client, &si_len);

  printf("Data received from %s:%d\n", inet_ntoa(s_client.sin_addr), \
	 s_client.sin_port);
  printf("%d bytes of data received : %s\n", bytes_received, recv_buf);

  // Sending the received packet back to the client
  strcpy(send_buf, recv_buf);
  bytes_sent = sendto(sock, send_buf, sizeof(send_buf), 0, \
		      (struct sockaddr*)&s_client, si_len);
  printf("%d bytes of data sent : %s\n", bytes_sent, send_buf);
  
  return 0;
}
 
  
  
