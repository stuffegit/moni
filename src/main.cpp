#include <fcntl.h>
#include <iostream>
#include <termios.h>
#include <unistd.h>

int open_serial(const char* device);
bool configure_serial(int fd);

int main() {
  const char* device = "/dev/ttyACM0";

  int fd = open_serial(device);
  if (fd < 0)
    return 1;

  if (!configure_serial(fd)) {
    close(fd);
    return 1;
  }

  std::cout << "Listening on " << device << "...\n";

  char buffer[256]; // Limit per flush

  while (true) {
    ssize_t n = read(fd, buffer, sizeof(buffer));
    if (n > 0) {
      std::cout.write(buffer, n);
      std::cout.flush();
    }
  }

  close(fd);
  return 0;
}

int open_serial(const char* device) {
  int fd = open(device, O_RDWR | O_NOCTTY);
  if (fd < 0) {
    perror("open");
    return -1;
  }
  return fd;
}

bool configure_serial(int fd) {
  termios tty{};

  if (tcgetattr(fd, &tty) != 0) {
    perror("tcgetattr");
    return false;
  }

  cfsetispeed(&tty, B115200);
  cfsetospeed(&tty, B115200);

  // Just default values from docs
  tty.c_cflag |= (CLOCAL | CREAD);
  tty.c_cflag &= ~CSIZE;
  tty.c_cflag |= CS8;      // 8-bit chars
  tty.c_cflag &= ~PARENB;  // no parity
  tty.c_cflag &= ~CSTOPB;  // 1 stop bit
  tty.c_cflag &= ~CRTSCTS; // no flow control

  tty.c_lflag = 0; // raw input
  tty.c_oflag = 0;
  tty.c_iflag = 0;

  tty.c_cc[VMIN] = 1; // read blocks for at least 1 byte
  tty.c_cc[VTIME] = 0;

  // No clue but it works
  if (tcsetattr(fd, TCSANOW, &tty) != 0) {
    perror("tcsetattr");
    return false;
  }

  return true;
}
