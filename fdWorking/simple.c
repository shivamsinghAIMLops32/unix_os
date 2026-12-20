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
  // _open takes a file path and flag for in which mode we wanna open this file
  // => if file opens returns a positive 0 to any integer if fails to find path
  // or open file then returns -1
  int fileDescriptor = _open("test.txt", _O_RDONLY);

  if (fileDescriptor == -1) {
    perror("Error in opening the file");
    return 1;
  }

  printf("File opened successfully with FD: %d\n", fileDescriptor);

  // buffer for reading from file and a no of bytes read from opened file
  // descriptor
  char buffer[128];
  int bytes_read;

  // Read from FD in a loop until we get EOf(end of file) = 0 or an error of -1
  // so we will loop until read no of bytes from opened FD is > 0
  // _read automatically starts to fill in bytes from 0th index in each loop so
  // no need to clear buffer after each iteration
  while ((bytes_read = _read(fileDescriptor, buffer, sizeof(buffer) - 1)) > 0) {
    buffer[bytes_read] = '\0';
    printf("%s\n", buffer);
  }

  // If bytes read is -1 then error
  if (bytes_read == -1) {
    perror("Error in reading the file");
    _close(fileDescriptor);
    return 1;
  }
  // _close is for closing a opened file resource as we do using defer(fileName)
  // in golang for freeing resources up
  _close(fileDescriptor);
  return 0;
}
