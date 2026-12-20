#include <corecrt_io.h>
#include <fcntl.h> // file control
#include <io.h>
#include <stdio.h>
#include <sys/stat.h>

void readFromFile(char fName[]) {
  int fd = _open(fName, _O_RDONLY);
  // dub takes old fileDescriptor and returns that file fileDescriptor to reuse
  // same connection
  int fd2 = _dup(fd);

  // it will take fd of old opened and put it as fileDescriptor table on 90th so
  // now we have fd at 3 and fd3 at 90
  int fd3 = _dup2(fd, 90);
  if (fd == -1) {
    perror("Error in opening the file");
    return;
  }

  char buff[8];
  int bytes_read;
  while ((bytes_read = _read(fd, buff, sizeof(buff) - 1)) > 0) {
    buff[bytes_read] = '\0';
    printf("%s\n", buff);
  }

  if (bytes_read == -1) {

    _close(fd);
    perror("error in readin from file");
  }
  _close(fd);
}

int main() {
  // opens a file if exists or if not exists the create a new file
  // _O_TRUNC means if file exists then start writin from first byte(char) of
  // file and if used _O_APPEND then it will append to the content already
  // present  in fill
  int fd = _open("writingFile.txt",
                 _O_WRONLY | _O_CREAT | _O_TRUNC | _S_IREAD | _S_IWRITE);
  if (fd == -1) {
    perror("Error in creating or reading the file");
    return 1;
  }

  int bytes_write;
  char buff[] = "hello world\ni am awesome bro";
  bytes_write = _write(fd, buff, sizeof(buff));

  if (bytes_write != sizeof(buff)) {
    _close(fd);
    perror("Error in writing to the file");
    return 1;
  }

  readFromFile("writingFile.txt");
  _close(fd);
  return 0;
}
