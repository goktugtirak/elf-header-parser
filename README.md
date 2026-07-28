# ELF Header Parser

A low-level C utility built to parse and read ELF (Executable and Linkable Format) binaries. I developed this tool to study Linux binary structures, system memory mapping, and reverse engineering concepts.

## Features
* **Memory Mapping:** Uses `mmap()` to load the binary into memory for highly efficient parsing.
* **Header Validation:** Checks magic bytes (`ELFMAG`) to verify the file format.
* **Architecture Analysis:** Identifies the architecture (32-bit or 64-bit) and endianness (Little/Big Endian) directly from the `e_ident` array.
* **Section Parsing:** Iterates through section headers and resolves section names (e.g., `.text`, `.bss`) by calculating offsets from the string table (`shstrndx`).

## Usage

**1. Compile the code:**
```bash
gcc read_elf_header.c -o read_elf_header```

**2. Run**
```bash
./read_elf_header <file_path>```

**Example Output**
```bash
this is elf file!
ELF
Architecture: 64-bit
Little Endian
entry point: 0x10c0
...
Section offset: 0x10c0
Section size: 1013
Section name string table index: 185
Section name: .text```

