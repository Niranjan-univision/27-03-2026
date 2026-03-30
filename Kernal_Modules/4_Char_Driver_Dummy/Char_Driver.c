#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/semaphore.h>
#include <linux/uaccess.h>
 
#define DEVICE_NAME "Niranjan"
 
/* Fake Device */
struct FakeDevice {
    char Buffer[100];
    struct semaphore sem;
} VirtualDevice;
 
/* Globals */
struct cdev *mcdev;
int Major_Number;
int ret;
dev_t Dev_Num;
 
/* Function declarations */
int device_open(struct inode *, struct file *);
int device_close(struct inode *, struct file *);
ssize_t device_read(struct file *, char __user *, size_t, loff_t *);
ssize_t device_write(struct file *, const char __user *, size_t, loff_t *);
 
/* File operations */
struct file_operations fops = {
    .owner = THIS_MODULE,
    .open = device_open,
    .release = device_close,
    .read = device_read,
    .write = device_write
};
 
/* Init */
static int driver_entry(void)
{
    ret = alloc_chrdev_region(&Dev_Num, 0, 1, DEVICE_NAME);
    if (ret < 0) {
        pr_info("Failed to allocate major number\n");
        return ret;
    }
 
    Major_Number = MAJOR(Dev_Num);
    pr_info("Major Number: %d\n", Major_Number);
 
    mcdev = cdev_alloc();
    mcdev->ops = &fops;
    mcdev->owner = THIS_MODULE;
 
    ret = cdev_add(mcdev, Dev_Num, 1);
    if (ret < 0) {
        pr_info("Error adding cdev\n");
        return ret;
    }
 
    sema_init(&VirtualDevice.sem, 1);
 
    return 0;
}
 
/* Open */
int device_open(struct inode *inode, struct file *filp)
{
    if (down_interruptible(&VirtualDevice.sem)) {
        pr_info("Could not lock device\n");
        return -EBUSY;
    }
 
    pr_info("Device Opened\n");
    return 0;
}
 
/* Read */
ssize_t device_read(struct file *filp, char __user *buf, size_t count, loff_t *off)
{
    pr_info("Reading Device\n");
 
    if (copy_to_user(buf, VirtualDevice.Buffer, count))
        return -EFAULT;
 
    return count;
}
 
/* Write */
ssize_t device_write(struct file *filp, const char __user *buf, size_t count, loff_t *off)
{
    pr_info("Writing Device\n");
 
    if (copy_from_user(VirtualDevice.Buffer, buf, count))
        return -EFAULT;
 
    return count;
}
 
/* Close */
int device_close(struct inode *inode, struct file *filp)
{
    up(&VirtualDevice.sem);
    pr_info("Device Closed\n");
    return 0;
}
 
/* Exit */
static void driver_exit(void)
{
    cdev_del(mcdev);
    unregister_chrdev_region(Dev_Num, 1);
    pr_info("Module unloaded\n");
}
 
module_init(driver_entry);
module_exit(driver_exit);
 
MODULE_LICENSE("GPL");
