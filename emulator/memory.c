#include "memory.h"
#include "CPU.h"

static int8_t physical_read(const CPU_state* cpu, uint32_t physical_addr) {
	if (physical_addr < PHYS_RAM_END) {
		return cpu->RAM[physical_addr];
	}
	else if (physical_addr < PHYS_ROM_END) {
		return cpu->ROM[physical_addr - PHYS_ROM_START];
	}
	else if (physical_addr < PHYS_MMIO_END) {
		return cpu->MMIO[physical_addr - PHYS_ROM_END];
	}
	return 0;
}

static void physical_write(CPU_state* cpu, uint32_t physical_addr, int8_t value) {
	if (physical_addr < PHYS_RAM_END) {
		cpu->RAM[physical_addr] = value;
	}
	else if (physical_addr < PHYS_ROM_END) {
		// [ Trigger fault?? ]
		return;
	}
	else if (physical_addr < PHYS_MMIO_END) {
		cpu->MMIO[physical_addr - PHYS_ROM_END] = value;
	}
}

int8_t memory_read(CPU_state* cpu, uint16_t address) {
	if (cpu->mmu_enabled) {
		uint8_t tlb_entry = address >> 12;
		uint16_t offset = address & 0x0fff;

		uint16_t pte = cpu->mmu_tlb[tlb_entry];

		uint8_t pfn = pte & 0b00111111; // Physical frame
		uint8_t pte_valid = (pte >> 6) & 1;
		uint8_t pte_writable = (pte >> 7) & 1;
		uint8_t pte_user = (pte >> 8) & 1;

		if (!pte_valid || (!pte_user && !cpu->kernel_mode)) {
			cpu->control_registers[C_FAR] = address;
			cpu_exception(cpu, 2, 0);
			return 0;
		}

		uint32_t real_address = (pfn << 12) | offset;
		return physical_read(cpu, real_address);
	}
	else {
		// 0x0000 -> 0xBFFF Maps to RAM
		// 0xC000 -> 0xFFFF Maps to ROM
		if (address < VAL_UPR_VIRT_WINDOW) return cpu->RAM[address];
		else return cpu->ROM[address - VAL_UPR_VIRT_WINDOW];
	}
}

void memory_write(CPU_state* cpu, uint16_t address, int8_t data) {
	if (cpu->mmu_enabled) {
		uint8_t tlb_entry = address >> 12;
		uint16_t offset = address & 0x0fff;

		uint16_t pte = cpu->mmu_tlb[tlb_entry];

		uint8_t pfn = pte & 0b00111111; // Physical frame
		uint8_t pte_valid = (pte >> 6) & 1;
		uint8_t pte_writable = (pte >> 7) & 1;
		uint8_t pte_user = (pte >> 8) & 1;

		if (!pte_valid || !pte_writable || (!pte_user && !cpu->kernel_mode)) {
			cpu->control_registers[C_FAR] = address;
			cpu_exception(cpu, 2, 0);
			return;
		}

		uint32_t real_address = (pfn << 12) | offset;
		physical_write(cpu, real_address, data);
	}
	else {
		// 0x0000 -> 0xBFFF Maps to RAM
		// 0xC000 -> 0xFFFF Maps to ROM
		if (address < VAL_UPR_VIRT_WINDOW) cpu->RAM[address] = data;
	}
}