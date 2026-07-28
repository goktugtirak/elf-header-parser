#include <elf.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#if defined(__LP64__)
#define ElfW(type) Elf64_ ## type
#else
#define ElfW(type) Elf32_ ## type
#endif

void read_elf_header(const char* elfFile) {

	int fd = open(elfFile, O_RDONLY);
	struct stat sb;
	if(fd != -1) {
		fstat(fd, &sb);

		ElfW(Ehdr) *header = mmap(0, sb.st_size, PROT_READ, MAP_SHARED,fd,0);

		ElfW(Shdr) *sections;
		sections = (ElfW(Shdr *))((unsigned char *)header + header->e_shoff);

		char *string_table;
		string_table = (char *)header + sections[header->e_shstrndx].sh_offset;

		if(memcmp(header->e_ident, ELFMAG, SELFMAG) == 0){
			printf("this is elf file!\n");
			printf("%s\n",header->e_ident);
			if(header->e_ident[EI_CLASS] == 1){
				printf("Architecture: 32-bit\n");
			}
			if(header->e_ident[EI_CLASS] == 2){
				printf("Architecture: 64-bit\n");
			}
			//printf("%d\n",header.e_machine);
			if(header->e_ident[EI_DATA] == 1){
				printf("Little Endian\n");
			}
			if(header->e_ident[EI_DATA] == 2){
				printf("Big Endian\n");
			}
			printf("entry point: 0x%lx\n",header->e_entry);
			
			for(int i=0;i<header->e_shnum;i++){
				printf("Section offset: 0x%lx\n",sections[i].sh_offset);
				printf("Section size: %ld\n",sections[i].sh_size);
				printf("Section name string table index: %d\n",sections[i].sh_name);
				printf("Section name: %s\n",string_table + sections[i].sh_name);
				
			}
		}
		munmap(header, sb.st_size);
		close(fd);
	}
}

int main(){
	const char *file = "string";
	read_elf_header(file);
	return 0;
}
