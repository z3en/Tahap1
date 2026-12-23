#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/mm.h>
#include <linux/timekeeping.h>

#define PROC_NAME "medicos_stats"
#define GROUP_TOKEN "Kelompok3-IK25C-003"

static int medicos_show(struct seq_file *m, void *v)
{
    struct sysinfo i;
    si_meminfo(&i);

    seq_printf(m, "distro: MedicOS Mini\n");
    seq_printf(m, "token: %s\n", GROUP_TOKEN);
    seq_printf(m, "uptime_sec: %lld\n", (long long)ktime_get_boottime_seconds());
    seq_printf(m, "total_ram_kb: %lu\n", i.totalram * (PAGE_SIZE / 1024));
    seq_printf(m, "free_ram_kb: %lu\n", i.freeram * (PAGE_SIZE / 1024));
    return 0;
}

static int medicos_open(struct inode *inode, struct file *file)
{
    return single_open(file, medicos_show, NULL);
}

static const struct proc_ops medicos_fops = {
    .proc_open = medicos_open,
    .proc_read = seq_read,
    .proc_lseek = seq_lseek,
    .proc_release = single_release,
};

static int __init medicos_init(void)
{
    if (!proc_create(PROC_NAME, 0444, NULL, &medicos_fops))
        return -ENOMEM;
    pr_info("medicos_stats: aktif di /proc/%s\n", PROC_NAME);
    return 0;
}

static void __exit medicos_exit(void)
{
    remove_proc_entry(PROC_NAME, NULL);
    pr_info("medicos_stats: dilepas\n");
}

module_init(medicos_init);
module_exit(medicos_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kelompok 3 - IK25C - MedicOS");
MODULE_DESCRIPTION("Modul Kernel Diagnostik Sistem di /proc");
