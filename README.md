# page_kernel

Linux kernel module to explore **page-level memory management**:

- `alloc_page()` allocation
- `struct page` internals
- PFN (Page Frame Number)
- physical address calculation

---

## overview

This module allocates a single memory page (4KB), inspects its metadata, prints details to kernel logs, and frees it on unload.

---

## what it does

on module load:

1. allocate one page (4KB)
2. get `struct page`
3. extract PFN (page frame number)
4. print page metadata
5. free page

---

## flow

module load
↓
alloc_page()
↓
struct page *
↓
page_to_pfn()
↓
print info
↓
__free_page()
↓
module ready


---

## build

```bash
make

sign (secure boot)
sudo /usr/src/linux-headers-$(uname -r)/scripts/sign-file sha256 \
~/kernel_keys/MOK.key \
~/kernel_keys/MOK.crt \
page_kernel.ko

load
sudo insmod page_kernel.ko

logs
dmesg | tail

example:
Page flags: 0x17ffffc0000000
Page refcount: 1
Page mapcount: 0
PFN: 1147426
Physical address: 118222000
Zone: Normal

unload
sudo rmmod page_kernel

core concept
struct page
struct page *page;

represents metadata of a physical memory page.
page pointer
     |
     v
+----------------------+
| struct page          |
|----------------------|
| flags                |
| refcount             |
| mapping              |
| lru                  |
+----------------------+
        |
        v
   actual RAM (4KB)

page allocation

page = alloc_page(GFP_KERNEL);

allocates one page (4KB)
GFP_KERNEL → normal kernel allocation

error handling
if (!page)
    return -ENOMEM;

PFN (page frame number)
pfn = page_to_pfn(page);

PFN = index of page in physical memory.
RAM pages:

PFN
0   page
1   page
2   page   <-- yours
3   page

physical address

physical address = PFN * PAGE_SIZE

key fields
flags
page->flags

state of page:

dirty
locked
active
reserved

refcount
page_ref_count(page)

number of users of this page.
mapcount
page_mapcount(page)

number of mappings in page tables.
zone
page_zone(page)->name

memory region:

DMA | NORMAL | HIGHMEM
interpretation
refcount = 1 → only your module owns page
mapcount = 0 → not mapped to user space
mapping = 0 → not file-backed
LRU = 0 → not tracked by reclaim yet
order = 0 → normal 4KB page
zone = Normal → standard RAM
analogy
struct page  = record
page pointer = pointer to record
PFN          = page index (number)



concept used in:

kernel memory management
page allocator
virtual memory subsystem
DMA and drivers
page cache / filesystem
notes
works only in kernel space
PFN is key to physical memory understanding
real drivers use:
dma_alloc_coherent()
get_free_pages()
warning

educational purpose only.

wrong usage may:

crash kernel
corrupt memory



