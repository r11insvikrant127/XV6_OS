#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

// Function to convert integer to string
void
itoa(int num, char *str)
{
  int i = 0;
  int sign = num;

  if(num < 0)
    num = -num;

  do{
    str[i++] = num % 10 + '0';
    num /= 10;
  } while(num > 0);

  if(sign < 0)
    str[i++] = '-';

  str[i] = '\0';

  // Reverse string
  int j, k;
  for(j = 0, k = i - 1; j < k; j++, k--){
    char temp = str[j];
    str[j] = str[k];
    str[k] = temp;
  }
}

int
main(void)
{
  int total = 0;
  char buffer[128];

  // Open log file
  int fd = open("logdata.txt", O_CREATE | O_WRONLY);

  if(fd < 0){
    printf(1, "Failed to open log file\n");
    exit();
  }

  for(int i = 0; i < 60; i++){

    // Generate system calls
    for(int j = 0; j < 100; j++){
      getpid();
    }

    int count = roll1108();

    total += count;

    char minute_str[16];
    char count_str[16];

    itoa(i, minute_str);
    itoa(count, count_str);

    // Construct output string
    char *p = buffer;

    p += strlen(strcpy(p, "Minute "));
    p += strlen(strcpy(p, minute_str));
    p += strlen(strcpy(p, ": "));
    p += strlen(strcpy(p, count_str));

    strcpy(p, " system calls\n");

    // Print and log
    printf(1, "%s", buffer);

    write(fd, buffer, strlen(buffer));

    // Simulate one minute
    sleep(100);
  }

  // Hourly average
  char avg_str[16];

  itoa(total / 60, avg_str);

  char *p = buffer;

  p += strlen(strcpy(p, "Hourly Average: "));
  p += strlen(strcpy(p, avg_str));

  strcpy(p, " system calls/min\n");

  printf(1, "%s", buffer);

  write(fd, buffer, strlen(buffer));

  close(fd);

  exit();
}
