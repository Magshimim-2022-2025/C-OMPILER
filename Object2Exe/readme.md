the linking process is ridiculously complicated and there is no way I will remember it all until I actually need it so I am writing things down!

the linking process on a high level only really contains a few steps
- parse the object files
- merge the mergeable sections
- do relocations
- format everything nicely according to the executable's format

sadly though each of these steps has a lot of necessitated knowledge in case you actually wish to implement one. 

seeing how this linker is written for the PE file architecture, a high level understanding of COFF files and their innerworkings is a must, also knowledge of the PE file structure is necessary.

in case you need a refresher on COFF object files and their structures see [[the COFF Object File]] 

// okay I am tired from writing the COFF object introduction, I will continue explaining our linker's 
// job next alarm or whenever I feel like it :)
