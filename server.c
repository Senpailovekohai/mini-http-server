#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main(void) {
int server_fd = socket(AF_INET, SOCK_STREAM, 0);

	if (server_fd<0){
		perror("socket failed");
		exit(1);
	}
	printf("Socket is made!! File descriptor= %d\n", server_fd);


	
	struct sockaddr_in address;
	address.sin_family =AF_INET;
	address.sin_addr.s_addr= INADDR_ANY;
	address.sin_port=htons(8080);

	if (bind(server_fd,(struct sockaddr *)&address, sizeof(address))<0){
	perror("bind failed");
	exit(1);
}
	printf("Port 8080 ma bind bhayo!\n");
       
	//listen 
	if (listen(server_fd, 5) <0){
	perror("listen failed");
	exit(1);
	}
	printf("Port 8080 ma sunirahechu...\n");

	//accept
	while(1){
		struct sockaddr_in client_addr;
		socklen_t client_len = sizeof(client_addr);

		int client_fd= accept(server_fd, (struct sockaddr *)&client_addr, &client_len );
		if (client_fd<0){
		perror("accept failed");
		continue;
	}
	printf("koi connect bhayo!IP= %s, port=%d, Client fd= %d\n",
	inet_ntoa(client_addr.sin_addr),
	ntohs(client_addr.sin_port),
	client_fd);

	char buffer[4096]={0};
	ssize_t bytes= read(client_fd, buffer, sizeof(buffer) -1);
	if (bytes>0){
	printf("--------Request -----\n%s\n-----------\n",buffer);
}

	char *response =
	"HTTP/1.1 200 0K\r\n"
	"Content-Type: text/html\r\n"
	"\r\n"
	"<h1>Hello from my C server!</h1>";
	write(client_fd, response, strlen(response));
	
	close(client_fd);
	
	
}

	 	
 close(server_fd);
	return 0;

}


