// these POSIx works in unix like open,read,etc
// #include <fcntl.h>
// int main() {
//   int fd = open("test.txt", O_RDONLY);
//   if (fd == -1) {
//     return 1;
//   }
//   return 0;
// }
//

// for windows we use _read
#include <fcntl.h>
#include <io.h>
#include <stdio.h>

int main() {
  int fileDescriptor = _open("test.txt", _O_RDONLY);

  if (fileDescriptor == -1) {
    perror("Error in opening the file");
    return 1;
  }

  printf("File opened successfully with FD: %d\n", fileDescriptor);
  _close(fileDescriptor);
  return 0;
}
