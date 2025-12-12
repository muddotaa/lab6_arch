#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/bug.h>

#include "hello1.h"

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("Lab6");
MODULE_DESCRIPTION("Hello2 module with parameter");

static unsigned int hello_count = 1;

module_param(hello_count, uint, 0444);
MODULE_PARM_DESC(hello_count, "How many times to print Hello");

static int __init hello2_init(void)
{
    unsigned int i;

    pr_info("hello2 loading, hello_count = %u\n", hello_count);

    /* === ПУНКТ I: BUG_ON замість -EINVAL === */
    BUG_ON(hello_count > 10);

    if (hello_count == 0 || (hello_count >= 5 && hello_count <= 10)) {
        pr_warn("weird value = %u\n", hello_count);
    }

    for (i = 0; i < hello_count; i++)
        print_hello();

    return 0;
}

static void __exit hello2_exit(void)
{
    pr_info("hello2 exit\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
