#include <stdio.h>

static void print_uptime(void) {

    // Читает UPTIME 
  FILE *fp = fopen("/proc/uptime", "r");

  if (fp == NULL) {
    return;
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

}

static void print_meminfo(void) {

  // Читаем MemInfo
  FILE * fp = fopen("/proc/meminfo", "r");

  if (fp == NULL) {
    return;
  }

  // 3 вида ОЗУ, которая используется в системе
  long total_kb = 0;
  long avail_kb = 0;
  long free_kb = 0;

  char line[256];

  while (fgets(line, sizeof(line), fp) != NULL) {

    sscanf(line, "MemTotal: %ld kB", &total_kb);
    sscanf(line, "MemAvailable: %ld kB", &avail_kb);
    sscanf(line, "MemFree: %ld kB", &free_kb);

  };

  fclose(fp);

  // Перевод из Кб в Гб
  double total_gb = total_kb / 1048576.0;
  double avail_gb = avail_kb / 1048576.0;
  double free_gb = free_kb / 1048576.0;
  double used_gb = total_gb - avail_gb;

printf("[RAM]: %.2f GB / %.2f GB (Free: %.2f GB, Avail: %.2f GB)\n",
       used_gb, total_gb, free_gb, avail_gb);
}

int main(void) {
  print_uptime();
  print_meminfo();
  return 0;
}
