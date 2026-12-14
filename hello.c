// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/moduleparam.h>
#include <linux/errno.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>

MODULE_AUTHOR("Stanislav Haponenko <gaponenko.stas@example.com>");
MODULE_DESCRIPTION("Hello, world! module with parameter and ktime list");
MODULE_LICENSE("Dual BSD/GPL");

static uint print_count = 1;
module_param(print_count, uint, 0444);
MODULE_PARM_DESC(print_count, "Number of times to print 'Hello, world!' (default=1)");

struct hello_event {
	struct list_head list;
	ktime_t timestamp;
};

static LIST_HEAD(event_list);

static int __init hello_init(void)
{
	uint i;
	struct hello_event *event;

	if (print_count == 0 || (print_count >= 5 && print_count <= 10)) {
		pr_warn("Warning: print_count is %u (0 or between 5 and 10)\n",
			print_count);
	} else if (print_count > 10) {
		pr_err("Error: print_count %u is greater than 10. Aborting.\n",
		       print_count);
		return -EINVAL;
	}

	for (i = 0; i < print_count; i++) {
		event = kmalloc(sizeof(*event), GFP_KERNEL);
		if (!event)
			return -ENOMEM;

		event->timestamp = ktime_get();
		list_add_tail(&event->list, &event_list);

		pr_info("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_event *event, *tmp;

	list_for_each_entry_safe(event, tmp, &event_list, list) {
		pr_info("Event time: %lld ns\n", ktime_to_ns(event->timestamp));
		list_del(&event->list);
		kfree(event);
	}
}

module_init(hello_init);
module_exit(hello_exit);
