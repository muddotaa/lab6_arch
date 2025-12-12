#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/bug.h>

#include "hello1.h"

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("Lab6");
MODULE_DESCRIPTION("Hello1 module with list and BUG");

struct hello_event {
    struct list_head list;
    ktime_t start;
    ktime_t end;
};

static LIST_HEAD(event_list);
static unsigned int counter;

void print_hello(void)
{
    struct hello_event *event;

    counter++;

    /* === НАВМИСНА ПОМИЛКА kmalloc === */
    if (counter == 5) {
        event = NULL;   // <-- пункт II
    } else {
        event = kmalloc(sizeof(*event), GFP_KERNEL);
    }

    BUG_ON(!event);     // <-- тут буде OOPS

    event->start = ktime_get();

    pr_info("Hello, world!\n");

    event->end = ktime_get();

    list_add_tail(&event->list, &event_list);
}
EXPORT_SYMBOL(print_hello);

void print_events(void)
{
    struct hello_event *event, *tmp;

    list_for_each_entry_safe(event, tmp, &event_list, list) {
        pr_info("Time spent: %lld ns\n",
                ktime_to_ns(ktime_sub(event->end, event->start)));
        list_del(&event->list);
        kfree(event);
    }
}
EXPORT_SYMBOL(print_events);

static int __init hello1_init(void)
{
    pr_info("hello1 loaded\n");
    return 0;
}

static void __exit hello1_exit(void)
{
    pr_info("hello1 exit\n");
    print_events();
}

module_init(hello1_init);
module_exit(hello1_exit);
