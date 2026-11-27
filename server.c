#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include<sys/time.h>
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

	int opt=1;
	setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
	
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

	struct timeval tv;
	tv.tv_sec = 5;
	tv.tv_usec = 0;
	setsockopt(client_fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

	char buffer[4096]={0};
	ssize_t bytes= read(client_fd, buffer, sizeof(buffer) -1);
	if (bytes<=0){
	close(client_fd);
	continue;
	}
	char method[16]= {0};
	char path[256]={0};
	sscanf(buffer, "%15s %255s", method, path);
	printf("Method=%s, Path = %s\n",method, path);

	char *response;
	if (strcmp(path, "/") == 0){
 		response=
	 "HTTP/1.1 200 OK\r\n"
       	 "Content-Type: text/html\r\n"
       	 "\r\n"
       	 "<h1>Home page!</h1><p><a href=\"/about\">About</a></p>";
}	else if (strcmp(path, "/about")==0){
		response =
		"HTTP/1.1 200 OK\r\n"
		"Content-Type: text/html\r\n"
		"\r\n"
		"<h1>About</h1><p> Yo server maile C ma lekheko ho!</p>";
	} else {
		response="HTTP/1.1 404 Not Found\r\n"
                "Content-Type: text/html\r\n"
                "\r\n"
                "<h1>404 - Page bhetiyena</h1>";
}
	write(client_fd, response, strlen(response));
	
	close(client_fd);	
	
}

	 	
 close(server_fd);
	return 0;

}


