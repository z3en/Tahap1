#include <stdio.h>
int main(void)
{
    FILE *fp = fopen("/proc/medicos_stats", "r");
    char line[128];
    if (!fp) { perror("Gagal membuka /proc/medicos_stats"); return 1; }
    while (fgets(line, sizeof(line), fp)) fputs(line, stdout);
    fclose(fp);
    return 0;
}
