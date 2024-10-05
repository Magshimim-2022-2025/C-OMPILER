namespace lInker
{
	// size : 20
	struct COFF_FILE_HEADER
	{
		public readonly ushort 		f_magic;		/* Magic number */	
		public readonly ushort 		f_nscns;		/* Number of Sections */
		public readonly uint 		f_timdat;		/* Time & date stamp */
		public readonly uint 		f_symptr;		/* File pointer to Symbol Table */
		public readonly uint 		f_nsyms;		/* Number of Symbols */
		public readonly ushort 		f_opthdr;		/* sizeof(Optional Header) */
		public readonly ushort 		f_flags;		/* Flags */

		public COFF_FILE_HEADER(ushort magic, ushort nscns, uint timdat, uint symptr, uint nsyms, ushort opthdr, ushort flags)
		{
			f_magic 	= magic;
			f_nscns 	= nscns;
			f_timdat  	= timdat;
			f_symptr 	= symptr;
			f_nsyms 	= nsyms;
			f_opthdr 	= opthdr;
			f_flags 	= flags;
		}
	}

	struct COFF_OPT_HEADER
	{
		public readonly ushort 		magic;          /* Magic Number                    */
		public readonly ushort 		vstamp;         /* Version stamp                   */
		public readonly ulong 		tsize;          /* Text size in bytes              */
		public readonly ulong 		dsize;          /* Initialised data size           */
		public readonly ulong 		bsize;          /* Uninitialised data size         */
		public readonly ulong 		entry;          /* Entry point                     */
		public readonly ulong 		text_start;     /* Base of Text used for this file */
		public readonly ulong 		data_start;     /* Base of Data used for this file */
	}

	// size : 30
	struct COFF_SECTION_HEADER
	{
		public readonly char[]		s_name;		/* Section Name */
		public readonly uint		s_paddr;	/* Physical Address */
		public readonly uint		s_vaddr;	/* Virtual Address */
		public readonly uint		s_size;		/* Section Size in Bytes */
		public readonly uint		s_scnptr;	/* File offset to the Section data */
		public readonly uint		s_relptr;	/* File offset to the Relocation table for this Section */
		public readonly uint		s_lnnoptr;	/* File offset to the Line Number table for this Section */
		public readonly ushort		s_nreloc;	/* Number of Relocation table entries */
		public readonly ushort		s_nlnno;	/* Number of Line Number table entries */
		public readonly uint		s_flags;	/* Flags for this section */
	
		public COFF_SECTION_HEADER(char[] name, uint paddr, uint vaddr, uint size, uint scnptr, uint relptr, uint lnnoptr, ushort nreloc, ushort nlnno, uint flags)
		{
			s_name		= name;				
			s_paddr		= paddr;		
			s_vaddr		= vaddr;		
			s_size		= size;				
			s_scnptr	= scnptr;		
			s_relptr	= relptr;		
			s_lnnoptr 	= lnnoptr;		
			s_nreloc 	= nreloc;		
			s_nlnno 	= nlnno;		
			s_flags 	= flags;
		}
	}

	// size : 18
	struct SYM_TREE_ENTRY
	{
		public readonly char[]		n_name;	    /* Symbol Name */
		public readonly uint		n_value;	/* Value of Symbol */
		public readonly ushort		n_scnum;	/* Section Number */
		public readonly ushort		n_type;		/* Symbol Type */
		public readonly byte		n_sclass;	/* Storage Class */
		public readonly byte		n_numaux;	/* Auxiliary Count */

		public SYM_TREE_ENTRY(char[] name, uint Value, ushort scnum, ushort type, byte sclass, byte numaux)
		{
			n_name 		= new char[8];
			n_value 	= Value; 
			n_scnum 	= scnum;
			n_type  	= type;
			n_sclass 	= sclass;
			n_numaux 	= numaux;

			name.CopyTo(n_name, 0);
		}
	}


	struct COFF_SECTION
	{
		public readonly COFF_SECTION_HEADER hdr; 		/* The header containing all needed info for section parsing */
		public readonly byte[]		 		content; 	/* the content of the section */
	
		public COFF_SECTION(COFF_SECTION_HEADER header, byte[] contentArr)
		{
			hdr = header;
			content = contentArr;
		}
	}

	interface IObjectFile
	{
		// variables
		COFF_FILE_HEADER 	hdr{get; set;}
		List<COFF_SECTION> 	sections{get; set;}

		// functions
		public abstract void parse();
		public abstract string toString();
	}
}