using System.Runtime.InteropServices;
using System;

namespace lInker
{
	// size : 20
	struct COFF_FILE_HEADER(ushort magic, ushort nscns, uint timdat, uint symptr, uint nsyms, ushort opthdr, ushort flags)
	{
		public readonly ushort f_magic = magic;		/* Magic number */	
		public readonly ushort f_nscns = nscns;		/* Number of Sections */
		public readonly uint f_timdat = timdat;		/* Time & date stamp */
		public readonly uint f_symptr = symptr;		/* File pointer to Symbol Table */
		public readonly uint f_nsyms = nsyms;		/* Number of Symbols */
		public readonly ushort f_opthdr = opthdr;		/* sizeof(Optional Header) */
		public readonly ushort f_flags = flags;     /* Flags */
	}


	struct COFF_OPT_HEADER(ushort magic, byte majorLinker, byte minorLinker, uint tsize, uint dsize, uint bsize, uint entry, uint text___main, uint data___main, uint ImageBase, uint SectionAlignment, uint FileAlignment, ushort MajorOSVersion, ushort MinorOSVersion, ushort MajorImageVersion, ushort MinorImageVersion, ushort MajorSubsystemVer, ushort MinorSubsystemVer, uint Win32Version, uint ImageSize, uint HeadersSize, uint checksum, ushort subsytem, ushort DLLChars, uint StackRsrvSize, uint StackCommitSize, uint HeapRsrvSize, uint HeapCommitSize, uint LoaderFlags, uint RVANumAndSizes)
	{
		public readonly ushort magic = magic;          	/* Magic Number                    */
		public readonly byte majorLinker = majorLinker;		/* the major linker version */
		public readonly byte minorLinker = minorLinker;		/* the minor linker version */
		public readonly uint tsize = tsize;          	/* Text size in bytes              */
		public readonly uint dsize = dsize;          	/* Initialised data size           */
		public readonly uint bsize = bsize;          	/* Uninitialised data size         */
		public readonly uint entry = entry;          	/* Entry point                     */
		public readonly uint text___main = text___main;    	/* Base of Text used for this file */
		public readonly uint data___main = data___main;    	/* Base of Data used for this file */
		public readonly uint ImageBase = ImageBase;			/* Preferred address of first byte when loaded into memory */
		public readonly uint SectionAlignment = SectionAlignment;	/* section padding */
		public readonly uint FileAlignment = FileAlignment;		/* file padding */
		public readonly ushort MajorOSVersion = MajorOSVersion;		/* major os version num */
		public readonly ushort MinorOSVersion = MinorOSVersion;		/* minor os version num */
		public readonly ushort MajorImageVersion = MajorImageVersion;	/* major version num of program */
		public readonly ushort MinorImageVersion = MinorImageVersion;	/* minor version num of program */
		public readonly ushort MajorSubsystemVer = MajorSubsystemVer;  /* major subsystem version */
		public readonly ushort MinorSubsystemVer = MinorSubsystemVer; 	/* minor subsystem version */
		public readonly uint Win32Version = Win32Version;		/* must be zero */
		public readonly uint ImageSize = ImageSize;			/* size of the entire image */
		public readonly uint HeadersSize = HeadersSize;		/* size of the headers */
		public readonly uint checksum = checksum;			/* not checked for regular programs, ignorable */
		public readonly ushort subsytem = subsytem;			/* see https://learn.microsoft.com/en-us/windows/win32/debug/pe-format#windows-subsystem */
		public readonly ushort DLLChars = DLLChars;			/* see https://learn.microsoft.com/en-us/windows/win32/debug/pe-format#dll-characteristics */
		public readonly uint StackRsrvSize = StackRsrvSize;		/* the size of the stack to reserve */
		public readonly uint StackCommitSize = StackCommitSize;	/* the size of the stack to commit */
		public readonly uint HeapRsrvSize = HeapRsrvSize;		/* the size of the heap to reserve */
		public readonly uint HeapCommitSize = HeapCommitSize;		/* the size of the heap to commit */
		public readonly uint LoaderFlags = LoaderFlags;		/* must be zero */
		public readonly uint RVANumAndSizes = RVANumAndSizes;   /* leave blank */
	}


	// size : 30
	struct COFF_SECTION_HEADER(char[] name, uint paddr, uint vaddr, uint size, uint scnptr, uint relptr, uint lnnoptr, ushort nreloc, ushort nlnno, uint flags)
	{
		public char[] s_name = name;		/* Section Name */
		public uint s_paddr = paddr;	/* Physical Address */
		public uint s_vaddr = vaddr;	/* Virtual Address */
		public uint s_size = size;		/* Section Size in Bytes */
		public uint s_scnptr = scnptr;	/* File offset to the Section data */
		public uint s_relptr = relptr;	/* File offset to the Relocation table for this Section */
		public uint s_lnnoptr = lnnoptr;	/* File offset to the Line Number table for this Section */
		public ushort s_nreloc = nreloc;	/* Number of Relocation table entries */
		public ushort s_nlnno = nlnno;	/* Number of Line Number table entries */
		public uint s_flags = flags;    /* Flags for this section */

		public override string ToString()
		{
			return String.Format("name\t: {0}\npaddr\t: {1}\nvaddr\t: {2}\nsize\t: {3}\nscnptr\t: {4}\nrelptr\t: {5}\nlnnoptr\t: {6}\nnreloc\t: {7}\nnlnno\t: {8}\nflags\t: {9}\n", new string(s_name), s_paddr, s_vaddr, s_size, s_scnptr, s_relptr, s_lnnoptr, s_nreloc, s_nlnno, s_flags);
		}
	}

	struct RELOCATION_ENTRY(uint vaddr, uint symndx, ushort type)
	{
		public uint r_vaddr = vaddr;    /* Reference Address */
		public uint r_symndx = symndx;    /* Symbol index */
		public ushort r_type = type;        /* Type of relocation */
	}

	// size : 18
	[StructLayout(LayoutKind.Explicit, Pack = 1)] // remove padding, basically
	struct SYM_TREE_ENTRY
	{
		[FieldOffset(0)]  	public readonly char[]		n_name;	    /* Symbol Name */
		[FieldOffset(8)]  	public readonly uint		n_value;	/* Value of Symbol */
		[FieldOffset(12)] 	public readonly ushort		n_scnum;	/* Section Number */
		[FieldOffset(14)] 	public readonly ushort		n_type;		/* Symbol Type */
		[FieldOffset(16)] 	public readonly byte		n_sclass;	/* Storage Class */
		[FieldOffset(17)] 	public readonly byte		n_numaux;	/* Auxiliary Count */

		public SYM_TREE_ENTRY(char[] name, uint Value, ushort scnum, ushort type, byte sclass, byte numaux)
		{
			this.n_name		= new char[8];
			this.n_value	= Value; 
			this.n_scnum 	= scnum;
			this.n_type  	= type;
			this.n_sclass 	= sclass;
			this.n_numaux 	= numaux;

			name.CopyTo(this.n_name, 0);
		}
	}


	struct COFF_SECTION
	{
		public readonly COFF_SECTION_HEADER hdr; 		/* The header containing all needed info for section parsing */
		public readonly byte[]		 		content; 	/* the content of the section */
		public List<RELOCATION_ENTRY> relocs;
		public COFF_SECTION(COFF_SECTION_HEADER header, byte[] contentArr)
		{
			this.hdr 		= header;
			this.content 	= contentArr;
			this.relocs 	= [];
		}

		public Tuple<COFF_SECTION, int> Merge(COFF_SECTION other)
		{
        	// Validate input
			if (new string(hdr.s_name) != new string(other.hdr.s_name))
			{
				throw new ArgumentException("Sections must have the same name to be merged.");
			}

        	// Check if sections are mergeable
			if (!IsMergeable(other))
			{
				throw new ArgumentException("Sections cannot be merged.");
			}

        	// Create a new section with merged content
			byte[] mergedContent = new byte[hdr.s_size + other.hdr.s_size + 1];
			Buffer.BlockCopy(content, 0, mergedContent, 0, (int)hdr.s_size);
			Buffer.BlockCopy(other.content, 0, mergedContent, (int)hdr.s_size, (int)other.hdr.s_size);				


        	// Update the header with the merged section's information
			COFF_SECTION_HEADER mergedHeader = hdr;
			mergedHeader.s_size += other.hdr.s_size;

			if(Globals.DEBUGGING)
			{
				Console.WriteLine("section name is " + new string(hdr.s_name));
				Console.WriteLine("section size pre merge : " + (int)hdr.s_size);
				Console.WriteLine("section size post merge : " + (int)mergedHeader.s_size);
				Console.WriteLine("size of the content is "  + mergedContent.Length);
				Console.WriteLine();	
			}
			
			
			return new (new COFF_SECTION(mergedHeader, mergedContent), (int) hdr.s_size);
		}

		private bool IsMergeable(COFF_SECTION other)
		{
        	return !other.content.SequenceEqual(this.content);
        }

        public override string ToString()
        {
        	System.Text.StringBuilder hexString = new System.Text.StringBuilder(this.content.Length);
    		
    		foreach (byte b in this.content)
    		{
        		hexString.Append(b.ToString("X2"));
    		}

    		
        	return hdr + hexString.ToString();
        }
    }

	struct IMAGE_IMPORT_DESCRIPTOR(ulong ogFirstThunk, ulong tds, ulong fwChain, ulong name, ulong firstThunk)
	{
		public readonly ulong OriginalFirstThunk = ogFirstThunk;
		public readonly ulong TimeDateStamp = tds;
		public readonly ulong ForwarderChain = fwChain;
		public readonly ulong Name = name;
		public readonly ulong FirstThunk = firstThunk;

		public override string ToString()
		{
			return "IMAGE_IMPORT_DESCRIPTOR("+OriginalFirstThunk + ", " + TimeDateStamp + ", " + ForwarderChain + ", " + Name + ", " + FirstThunk + ");";
		}
	};


	struct LINKER_DATA_IMAGE_IMPORT_DATA(uint iat, uint imp, uint hint, string name, uint dllHead)
	{
		public uint IAT = iat;
		public uint impAT = imp;
		public uint hint = hint;
		public uint dllHead = dllHead;
		public string name = name;
	}

	struct LINKER_DATA_IMPORT_HEADER(byte[] Content)
	{
		public byte[] content = Content;	
	}

	interface IObjectFile
    {
		// variables
    	COFF_FILE_HEADER 	hdr{get; set;}
    	List<COFF_SECTION> 	sections{get; set;}

		// functions
    	public abstract void parse();
    	public abstract string ToString();
    }

}