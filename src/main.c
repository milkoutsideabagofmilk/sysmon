#include <stdio.h>

int main(void) {

  // Читает UPTIME 
  FILE *fp = fopen("/proc/uptime", "r");

  if (fp == NULL) {
    return 1;
  }
  // Перевод времени в часы -> минуты -> секунды
  double seconds = 0.0;

  fscanf(fp, "%lf", &seconds);
  fclose(fp);

  long total_sec = (long)seconds;
  long hours = total_sec / 3600;
  long min = (total_sec % 3600) / 60;

  // Выводит все время с момента запуска системы
  printf("[UPTIME]: %ldh %ldm\n", hours, min);

  return 0;
}
