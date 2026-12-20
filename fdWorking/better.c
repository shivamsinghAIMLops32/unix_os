#include <fcntl.h>
#include <io.h>
#include <stdio.h>

int main() {
  // opens a file to get file descriptor
  int fd = _open("test.txt", O_RDONLY);

  if (fd == -1) {
    perror("Error in opening file");
    return 1;
  }

  // as  now file is opened we can simply read from it
  int bytes_read;
  char
      buffer[8]; // 8 bytes of buffer to store 8 bytes read from files via _read
  // we used char buffer cause in c each byte represent a chat cause we dont use
  // utf-8 encoding for speacial charcter which are more than 1 byte like emoji
  // emoji's ,chinese texts take upto 4 bytes = 32 bits or rune as char in
  // golang cause bytes are uint8  = 8 bit or 1 byte in golang for normal words
  // not specials charcter

  while ((bytes_read = _read(fd, &buffer, sizeof(buffer))) > 0) {
    fwrite(buffer, 1, bytes_read, stdout);
  }

  if (bytes_read == -1) {
    _close(fd);
    perror("Error in reading file");
  }

  _close(fd);
  return 0;
}
