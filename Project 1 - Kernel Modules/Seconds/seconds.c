/**
 * seconds.c
 * Adrian Aldridge
 * Project 1
 * Modified from jiffies.c to create a /proc/seconds
 * file that reports the number of seconds elapsed
 * since the module was loaded.
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/version.h>
#include <asm/uaccess.h>
#define BUFFER_SIZE 128

#define PROC_NAME "seconds"
#define MESSAGE "Elapsed seconds: %lu\n"

/**
 * Stores the value of jiffies when the module is loaded.
 */
unsigned long start_jiffies;

/**
 * Function prototypes
 */
ssize_t proc_read(struct file *file, char *buf, size_t count, loff_t *pos);

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 6, 0)
static struct proc_ops proc_ops = {
        .proc_read = proc_read,
};
#else
static struct file_operations proc_ops = {
        .owner = THIS_MODULE,
        .read = proc_read,
};
#endif

/* This function is called when the module is loaded. */
int proc_init(void)
{
        // stores the current jiffies value when the module loads
        start_jiffies = jiffies;

        // creates the /proc/seconds entry
        proc_create(PROC_NAME, 0, NULL, &proc_ops);

        printk(KERN_INFO "/proc/%s created\n", PROC_NAME);

        return 0;
}

/* This function is called when the module is removed. */
void proc_exit(void)
{
        // removes the /proc/seconds entry
        remove_proc_entry(PROC_NAME, NULL);

        printk(KERN_INFO "/proc/%s removed\n", PROC_NAME);
}

/**
 * This function is called each time /proc/seconds is read.
 */
ssize_t proc_read(struct file *file, char __user *usr_buf, size_t count, loff_t *pos)
{
        int rv = 0;
        char buffer[BUFFER_SIZE];
        static int completed = 0;
        unsigned long elapsed_seconds;

        if (completed) {
                completed = 0;
                return 0;
        }

        completed = 1;

        // calculates the number of seconds since the module was loaded
        elapsed_seconds = (jiffies - start_jiffies) / HZ;

        rv = sprintf(buffer, MESSAGE, elapsed_seconds);

        // copies the contents of buffer to userspace usr_buf
        copy_to_user(usr_buf, buffer, rv);

        return rv;
}


/* Macros for registering module entry and exit points. */
module_init(proc_init);
module_exit(proc_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Seconds Module");
MODULE_AUTHOR("Adrian Aldridge");