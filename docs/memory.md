# Memory Structure and the MMU

## Memory Structure
| Address Range | Size | Description |
| --- | --- | --- |
| `0x00000` - `0x2FFFF` | 192 KB | Physical RAM Pool (managed as page frames by the MMU) |
| `0x30000` - `0x37FFF` | 32 KB | System ROM / Firmware / BIOS |
| `0x38000` - `0x3FFFF` | 32 KB | Physical MMIO (memory mapped io) and Peripherals |

The physical address bus is 18 bit, giving 256kb of addressable bytes. Both virtual pages and physical pages are 4kb.

## Startup Behavior
On startup the MMU is disabled, so we map virtual address `0xC000` directly to the start of ROM at physical address `0x30000`. We also start the PC at `0xC000`. This provides 16kb of virtual space mapped to the ROM without the MMU. Virtual addresses `0x0000` - `0xBFFF` are mapped to normal RAM starting at physical address `0x00000`. This provides 48kb of RAM for the bootloader.

## Memory Management Unit (MMU)
The 64kb virtual space is split into sixteen 4kb pages. The 256kb physical space is treated as 64 4kb pages.  
Every 16-bit virtual address passes through the MMU to be converted into an 18-bit physical address using the translation look aside buffer (TLB) which is a small buffer storing information on each of the 16 page table entries.

### Virtual Address Structure
Virtual addresses are 16-bit and consist of a 4 bit page number followed by a 12 bit offset. You do not need to worry about how the page number changes while writing standard assembly, and you can treat the virtual address as one contiguous addressable space from `0x0000` to `0xFFFF`.  
`[4 bits for page number (0-15)] [12 bits for offset in page (0x0000-0xFFF)]`

### Page Table Entry (PTE)
There are 16 page table entries in the TLB, which can be accessed with a 4-bit virtual page number (VPN). Each page table entry contains a 6 bit physical frame number (PFN) and flags: valid; write enabled; kernel only mode. The VPN acts as the address to the TLB and the remaining 12 bits of the virtual address, the offset, are added directly as the offset on the output of the TLB creating `[PFN (6b)] [Offset (12b)]` which is the 18-bit physical address we needed.

| Bit Range | Field Name | Description |
| --- | --- | --- |
| `[5:0]` | PFN | Points to one of the 64 physical page frames |
| `[6]` | Valid | `1` = Page is valid, `0` = page fault if used |
| `[7]` | Writable | `1` = Read & write possible, `0` = read only |
| `[8]` | User | `1` = Accessible by any program, `0` = can only read or write if in kernel mode |
| `[15:9]` | Reserved | - |

To create a page table entry you can use the `pte` instruction and supply the VPN first via a register, followed by PTE.
```asm
mov r0, 0xc ; virtual page c
; Physical frame 48, valid = true, writable = true, user = true
; 0b0000000 1(U) 1(W) 1(V) 110000(PFN)
mov r1, 0b0000000111110000

pte r0, r1
```

Additionally you can use `mmuon` & `mmuoff` to only enable/disable the MMU. However, `eret` will enable the MMU, and `sys` will disable the MMU. `mfl` can be used to flush the translation look aside buffer.

## Endianness
The CPU uses little-endian when storing numbers, i.e. `0xaabb` is stored as bytes `0xbb`, `0xaa`, with `0xaa` being placed in the higher memory address rather than the lower. When a word is loaded into a register the bytes are swapped so to put the number in normal form for operations.