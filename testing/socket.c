#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

int main() {
  int sfd = socket(AF_UNIX, SOCK_STREAM, 0);

  struct sockaddr_un addr;

  memset(&addr, 0, sizeof(addr));

  addr.sun_family = AF_UNIX;
  strncpy(addr.sun_path, "tmp_sock", sizeof(addr.sun_path) - 1);

  remove("tmp_sock");
  bind(sfd, (struct sockaddr *)&addr, sizeof(addr));
  listen(sfd, 5);
  int cfd = accept(sfd, NULL, NULL);

  char buf[100];

  ssize_t n;

  while ((n = read(cfd, buf, sizeof(buf))) > 0) {

    write(STDOUT_FILENO, buf, n);
  }
  close(cfd);
  close(sfd);
}
