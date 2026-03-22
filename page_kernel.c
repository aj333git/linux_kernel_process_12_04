#include <linux/module.h>
#include <linux/init.h>
#include <linux/mm.h>
#include <linux/highmem.h>

static int __init page_init(void)
{
    struct page *page;
    unsigned long pfn;

    page = alloc_page(GFP_KERNEL);
    if (!page)
        return -ENOMEM;

    pfn = page_to_pfn(page);

    pr_info("Allocated page at PFN: %lu\n", pfn);
    pr_info("Page flags: 0x%lx\n", page->flags);
    pr_info("Page flags: %lx\n", page->flags);

pr_info("Page refcount: %d\n", page_ref_count(page));

pr_info("Page mapcount: %d\n", page_mapcount(page));

pr_info("PFN: %lu\n", page_to_pfn(page));

pr_info("Physical address: %llx\n",
        (unsigned long long)(page_to_pfn(page) << PAGE_SHIFT));

pr_info("LRU next pointer: %px\n", page->lru.next);

pr_info("Mapping pointer: %px\n", page->mapping);

pr_info("Compound order: %u\n", compound_order(page));

pr_info("Zone: %s\n", page_zone(page)->name);

    __free_page(page);
    return 0;
}

static void __exit page_exit(void)
{
    pr_info("Page module unloaded\n");
}

module_init(page_init);
module_exit(page_exit);
MODULE_LICENSE("GPL");
