*:cough: 😷*

## Introduction 

COFF object files (COFF stands for Common Object File Format) are object files, they are used mostly with PE executables, used to be used in Unix systems until it was replaced with ELF due to being too complicated. 

## every COFF object file is built in the following way

FILE HEADER - 20 bytes
OPTIONAL HEADER - ? bytes
SECTION HEADERS - 40 * numOfSections bytes
SECTION'S DATA - ? bytes
SYMBOL TABLE - 18 * symbol count
STRING TABLE - ? bytes

## Though there is more
other than these there are also 2 more sections that could show up when reading an O file, we omitted them because our assembler does not produce them, seeing how they're obsolete.
these sections are the following

- RELOCATION TABLE
- SLN TABLE

[relocations](https://www.delorie.com/djgpp/doc/coff/reloc.html) are mandatory if you compile for 64 bit windows, though you don't need to know anything about them for the purposes of this project. they are a fairly complicated concept that is not used due to the ability to be omitted. 


[SLN](https://wiki.osdev.org/COFF#:~:text=reference%20(type%2020).-,Line%20Number%20Entries,-Line%20number%20entries) stands for Section Line Numbers, and is only used for debugging purposes, also omitted, both for simplicity and due to lack of need.

the rest of the file is structured according to the table here : [[#every COFF object file is built in the following way]]

## Exploring the file Header

the file header is built in the following manner:

```c#
ushort    magic;
ushort    numberOfSections;
uint      timestamp;
uint      symbolTablePtr;
uint      numberOfSymbols;
ushort    optionalHeaderSize;
ushort    flags;
```

when the `symbolTablePtr`  variable refers to the offset within the file of the symbol table (see [[#the symbol table]]) and `numberOfSymbols` refers to the number of symbols within the symbol table.

magic is basically a platform code, when linking check it to make sure the object file matches the architecture and  platform you're building for, seeing how we compile for 32bit windows, the magic should always be set to `332`.

timestamp is obsolete, no need to check it during linking and when assembling you can leave it as `0000h`

the optional header should also not be set when assembling.



## okay, but like wtf are sections?

well, the 2 following parts of the file are the section headers, and section data.

the section header is a 40 byte long header, containing the following: 
```cs
char[8]		SectionName;
uint		PhysicalAddress;
uint		VirtualAddress;
uint		SectionSize;	
uint		SectionPointer;	
uint		SectionRelocationPointer;
uint		SectionLineNumberPointer;
ushort		NumberOfRelocationEntries;
ushort		NumberOfLineNumberEntries;
uint		SectionFlags;
```


the section's name is an 8 character long string, containing nothing of note normally.

the physical address is a thing set by the linker, when creating the object file in the assembler you can pass 0, though during linking it's only changed if the section needs to be in a certain location in memory, otherwise this can be ignored all together

the virtual address normally includes the same value as the physical address, though again this value only matters for linking and afterwards, which are not parts we care about 😇

the following 2 integers, section size and section pointer, both refer to the section's data part, the pointer lists the offset from the start of the object file where the data starts, and the size lists the length ( in bytes ) of the section's data, we'll touch more on what that means in a little.

Section Relocation Pointer and Section Line Number Pointer are both obsolete and shall be set to `0000h` during assembling.

same goes for the next 2 shorts, Number Of Relocation Entries and Number Of Line Number Entries shall also both be set to `00h` during assembling, they are ignored during linking.

table of flags that can be set included [here](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format#section-flags)

## the section's data

the data is just encoded assembly, read as bytes :)
sorry for stringing you on this long just to say that I was getting bored covering the file's structure


## the symbol table

the symbol table contains entries, each 18 bytes long, each containing the following info:

```cs
char[8]		symbolName;
uint		symbolValue;
ushort		symbolSectionNum;
ushort		symbolType;
byte		SymbolStorageClass;
byte		NumAux;
```

symbol name is just the name of the symbol, normally either the name of the function it represents or just a random string of size 8.

symbol value is a bit complicated, see table [here](https://www.delorie.com/djgpp/doc/coff/symtab.html#values:~:text=Meanings%20of%20the%20Values) to wrap your head around it.

symbol section num is just what it sounds like, it's the index of the section that this symbol is representing when the sections are treated as an array ( 1 indexed ) (see [[#okay, but like wtf are sections?]]  and [[#the section's data]])


the symbol type is one of 3 values:

- 0 - undefined
- 1 - regular symbol
- 2 - debugging symbol

our linker does not support symbols defined with 2 value (ignores them) and our assembler should not be generating them.

have you actually read everything up to this point? 
why, shaked?
I spent like an hour writing this, why are you actually reading this?

the storage class takes one of 2 values:
- 2 - external
- 3 - static

numAux is the number of axillaries using this symbol, if you don't understand what that means, that's okay. I don't either :)


## the string table

the final actual part of the file that we care about - the string table, 
it starts immediately after the symbol table, and its first 4 bytes include its size, afterwards you can just read it in its entirety.

in order to actually extract the strings from it you can just read it, and split on null terminator (`\0`)  
if you want to jump directly to the string table from the start of the file you can use the following formula:
$$
String Table Offset = File Header.SymbolTablePointer + File Header.NumberOfSymbols * 18
$$

## end!

that's just about it.. this was a deep dive into how COFF files are built, you can consult it in case you need help, and if you feel like information is missing, feel free to add it!