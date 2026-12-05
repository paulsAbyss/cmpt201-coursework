
#include <sys/socket.h>
#include <sys/un.h>

int main() {

  int listen_fd = socket(AF_UNIX, SOCKET_STREAM, 0);
  if (listen_fd < 0) {
    perror("SOCKET ERROR");
    exit();
  }

  struct sockaddr_un my_addr {};

  if (bind(listen_fd, (struct sockaddr* )&my_addr, sizeof(struct sockaddr_un)) == ;
  listen();
  int connection_fd = accept(); // blocking
  read(connection_fd, ___);
  write(connection_fd, ___);

  close(connection_fd);
  close();
}
