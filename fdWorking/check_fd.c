// checking if fd is open or not
#include <Windows.h>
#include <fcntl.h>
#include <io.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

bool check_fd_valid(int fd) {
  // from fcntl we will extract flag which tells if this fd is opened or not
  // if it is open then  positive number is given so +int != -1 true is return
  // int flags = fcntl(fd, _F_GETFD);
  // return flags != -1

  // for windows
  intptr_t handle = _get_osfhandle(fd);
  return handle != -1;
}

int main(int argc, char **argv) {
  // taking arguments from user
  // argv is the string provided by user in terminal
  // argc is no of arguments passed in terminal or flag, 1st argument is program
  // name so => .\check.exe 2 oe .\check 80
  if (argc < 2) {
    fprintf(stderr, "Usage: check-fd <number>\n");
    return 1;
  }

  int fdNumber = atoi(argv[1]);
  printf("fd %d", fdNumber);
  if (check_fd_valid(fdNumber)) {
    printf("good\n");
  } else {
    printf("bad\n");
  }
  return 0;
}
