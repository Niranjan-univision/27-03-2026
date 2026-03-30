/* File Name: hello.c
 * Description: Simple Linux kernel module (init + exit)
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

#define DRIVER_NAME "hello_module"

/* Module metadata */
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Niranjan");
MODULE_DESCRIPTION("A simple hello kernel module");
MODULE_VERSION("1.0");

/* Init function */
static int __init hello_init(void)
{
    pr_info("%s: Hello from kernel module\n", DRIVER_NAME);
    return 0;  // MUST return 0 on success
}

/* Exit function */
static void __exit hello_exit(void)
{
    pr_info("%s: Goodbye from kernel module\n", DRIVER_NAME);
}

/* Register init and exit functions */
module_init(hello_init);
module_exit(hello_exit);
 	
