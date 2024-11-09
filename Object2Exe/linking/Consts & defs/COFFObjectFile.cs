using System.IO;
using System.Linq;
using System.Text;


// for info on shortnames please see https://learn.microsoft.com/en-us/windows/win32/debug/pe-format#symbol-name-representation

namespace lInker
{
	class COFFObjectFile : IObjectFile
	{
		string path = "";
		public COFF_FILE_HEADER hdr{get; set;}
		public List<COFF_SECTION> sections{get; set;}
		public List<SYM_TREE_ENTRY> SymTree{get; set;}
		public char[] strings;
		public string filename;
		
		public COFFObjectFile(string path)
		{
			this.hdr 	 	= new(0,0,0,0,0,0,0);
			this.sections 	= new();
			this.path 		= path;
		}


		public void parse()
		{
			#region extract file header 

			byte[] file_header = new byte[20];
			int offset = 0;

    		// read the first 20 bytes of the file into file_header array
			using (FileStream fsSource = new FileStream(this.path, FileMode.Open, FileAccess.Read))
			{
    			int n = fsSource.Read(file_header, 0, 20);
			}

			// extract the content of the header
			this.hdr = extractFileHeader(file_header, ref offset);
			
			#endregion

			#region extract sections

			byte[] headers_bytes = new byte[(int)Constants.SECTION_HEADER_SIZE * this.hdr.f_nscns];
			offset = 20; 

			if(this.hdr.f_opthdr > 0)
			{
				offset += this.hdr.f_opthdr;
			}

			using (FileStream fsSource = new FileStream(this.path, FileMode.Open, FileAccess.Read))
			{
				fsSource.Seek(offset, SeekOrigin.Begin); // skip to the start of the first section header
    			int n = fsSource.Read(headers_bytes, 0, ((int)Constants.SECTION_HEADER_SIZE * (int)this.hdr.f_nscns)); // read all section headers
			}

			#endregion

			long fileOffsetToStringTable =this.hdr.f_symptr + ((int)Constants.SYM_TABLE_ENTRY_SIZE * (int)this.hdr.f_nsyms);
			this.strings = extractStrings(fileOffsetToStringTable);

			#region extract symbol table

			// read bytes into the array
			var tableContent = new byte[((int)Constants.SYM_TABLE_ENTRY_SIZE * (int)this.hdr.f_nsyms)];
			using (FileStream fsSource = new FileStream(this.path, FileMode.Open, FileAccess.Read))
			{
				fsSource.Seek(this.hdr.f_symptr, SeekOrigin.Begin); // skip to the table
    			int n = fsSource.Read(tableContent, 0, ((int)Constants.SYM_TABLE_ENTRY_SIZE * (int)this.hdr.f_nsyms)); // read it
			}
			// parse the items from said array
			this.SymTree = extractSymTable(tableContent, this.hdr.f_nsyms, ref offset);
			
			#endregion

			#region extract relocation table

			
			
			#endregion

			offset = 0;
			this.sections = extractSections(headers_bytes, ref offset);
		}

		private char[] extractStrings(long startPtr)
		{
			uint size = 0;
			byte[] res;
			int tmp = 0;

			
			using (FileStream fsSource = new FileStream(this.path, FileMode.Open, FileAccess.Read))
			{
				byte[] length = new byte[4];
				fsSource.Seek(startPtr, SeekOrigin.Begin); // skip to the table
    			int n = fsSource.Read(length, 0, 4); // read it
				size = Helper.extractInt(length, ref tmp);
			}

			res = new byte[size];

			using (FileStream fsSource = new FileStream(this.path, FileMode.Open, FileAccess.Read))
			{
				fsSource.Seek(startPtr + 4, SeekOrigin.Begin); // skip to the table
    			int n = fsSource.Read(res, 0, (int)size); // read it
			}

			char[] actualRes = new char[size];
			int i = 0;
			foreach(byte letter in res)
			{
				actualRes[i] = (char)letter;
				
				if(globals.DEBUGGING)
					Console.Write((char)letter);
				
				i++;
			}

			if(globals.DEBUGGING)
			{
				Console.WriteLine();
				Console.WriteLine("strings table size : " + size);
			}
		
			return actualRes;
		}


		private COFF_FILE_HEADER extractFileHeader(byte[] fileHeader, ref int offset)
		{
			COFF_FILE_HEADER res;
			
			// initialize all variables that are about to be set	
			ushort f_magic, f_nscns;
			uint f_timdat, f_symptr, f_nsyms;
			ushort f_opthdr,f_flags; 

			// set offset to 0
			offset = 0;

			#region file header info extraction
			// extract info from the header, see https://learn.microsoft.com/en-us/windows/win32/debug/pe-format#coff-file-header-object-and-image
			f_magic = Helper.extractUshort(fileHeader, ref offset);
			f_nscns = Helper.extractUshort(fileHeader, ref offset);
			f_timdat = Helper.extractInt(fileHeader, ref offset);
			f_symptr = Helper.extractInt(fileHeader, ref offset);
			f_nsyms = Helper.extractInt(fileHeader, ref offset);
			f_opthdr = Helper.extractUshort(fileHeader, ref offset);
			f_flags = Helper.extractUshort(fileHeader, ref offset);
			#endregion

			#region file header info debugging output
			// print all the values we just extracte to the screen
			
			if(globals.DEBUGGING)
			{
				Console.WriteLine("magic : " + f_magic);			
				Console.WriteLine("number of sections : " + f_nscns);			
				Console.WriteLine("timestamp : " + f_timdat);			
				Console.WriteLine("symbol table location : " + f_symptr);
				Console.WriteLine("symbol count : " + f_nsyms);
				Console.WriteLine("optional header size : " + f_opthdr);
				Console.WriteLine("flags are : " + f_flags);
			}

			#endregion

			// create a new header consisting of the correct info and set it
			res = new(f_magic, f_nscns, f_timdat, f_symptr, f_nsyms, f_opthdr, f_flags);
			return res;
		}

		private List<SYM_TREE_ENTRY> extractSymTable(byte[] tableContent, long f_nsyms, ref int offset)
		{

			// set offset to 0
			offset = 0;

			// init results
			List<SYM_TREE_ENTRY> res = new();

			// extract symbol table
			for(long i = 0; i < f_nsyms; i++)
			{
				char[]		n_name;	    /* Symbol Name */
				uint		n_value;	/* Value of Symbol */
				ushort		n_scnum;	/* Section Number */
				ushort		n_type;		/* Symbol Type */
				byte		n_sclass;	/* Storage Class */
				byte		n_numaux;	/* Auxiliary Count */

				// extract vars
				n_name = Encoding.ASCII.GetString(tableContent.Skip(offset).Take(8).ToArray()).ToCharArray(); offset += 8;
				n_value = Helper.extractInt(tableContent, ref offset);
				n_scnum = Helper.extractUshort(tableContent, ref offset);
				n_type = Helper.extractUshort(tableContent, ref offset);
				n_sclass = tableContent[offset++];
				n_numaux = tableContent[offset++];

				// second symbol is always the name of the object file
				if(i == 1)
				{
					this.filename = new string(n_name);
					if(globals.DEBUGGING)
						Console.WriteLine("SET FILENAME TO " + this.filename);
				}
				
				#region shortname parsing

				List<byte> nameAsBytes = new();
				foreach (char ch in n_name)
				{
					nameAsBytes.Add((byte)ch);
				}

				int tmp = 0;
				bool allZeroes = (Helper.extractInt(nameAsBytes.ToArray(), ref tmp) == 0);

				// shortname!
				if(allZeroes)
				{
					uint StringsOffset = Helper.extractInt(nameAsBytes.ToArray(), ref tmp);
					for(int o = 0; o < 8; o++)
					{
						try
						{
							if(globals.DEBUGGING)
								Console.WriteLine(StringsOffset + o);
							
							n_name[o] = this.strings[StringsOffset + o];
						}
						catch(System.Exception ex)
						{
							if(globals.DEBUGGING)
								Console.WriteLine("oops, there was a problem parsing this short name... the original name was empty prolly");
						}
					}
					
					if(globals.DEBUGGING)
					{
						foreach(char ch in n_name)
						{
							Console.Write(ch);
						}
					}
				}
				#endregion

				#region debugging output
				
				// print vars
				if(globals.DEBUGGING)
				{
					Console.WriteLine("Symbol Name \t\t: " + new string(n_name));
					Console.WriteLine("Symbol Value \t\t: " + n_value);
					Console.WriteLine("Symbol Section Num \t: " + n_scnum);
					Console.WriteLine("Symbol Type \t\t: " + n_type);
					Console.WriteLine("Symbol Storage Class \t: " + n_sclass);
					Console.WriteLine("Number Of Auxilaries \t: " + n_numaux);
					Console.WriteLine("\n\n");
				}

				#endregion

				SYM_TREE_ENTRY currEntry = new (n_name, n_value, n_scnum, n_type, n_sclass, n_numaux);
				res.Add(currEntry);
			}
			return res;
		}

		private List<COFF_SECTION> extractSections(byte[] headersBytes, ref int offset)
		{
			List<COFF_SECTION> res = new(); 
			for(int i = 0; i < this.hdr.f_nscns; i++)
			{
				char[]		s_name;		/* Section Name */
				uint		s_paddr;	/* Physical Address */
				uint		s_vaddr;	/* Virtual Address */
				uint		s_size;		/* Section Size in Bytes */
				uint		s_scnptr;	/* File offset to the Section data */
				uint		s_relptr;	/* File offset to the Relocation table for this Section */
				uint		s_lnnoptr;	/* File offset to the Line Number table for this Section */
				ushort		s_nreloc;	/* Number of Relocation table entries */
				ushort		s_nlnno;	/* Number of Line Number table entries */
				uint		s_flags;	/* Flags for this section */

				s_name 		= Encoding.ASCII.GetString(headersBytes.Skip(offset).Take(8).ToArray()).ToCharArray(); offset += 8;
				s_paddr 	= Helper.extractInt(headersBytes, ref offset);
				s_vaddr 	= Helper.extractInt(headersBytes, ref offset);
				s_size 		= Helper.extractInt(headersBytes, ref offset);
				s_scnptr 	= Helper.extractInt(headersBytes, ref offset);
				s_relptr 	= Helper.extractInt(headersBytes, ref offset);
				s_lnnoptr 	= Helper.extractInt(headersBytes, ref offset);
				s_nreloc 	= Helper.extractUshort(headersBytes, ref offset);
				s_nlnno	 	= Helper.extractUshort(headersBytes, ref offset);
				s_flags	 	= Helper.extractInt(headersBytes, ref offset);

				#region dealing with shortnames

				byte[] name_bytes = new byte[8];
				if(globals.DEBUGGING)
					Console.WriteLine(s_name);

				foreach (char ch in s_name)
				{
					name_bytes[i] = (byte)ch;
				}

				/*
				uint headVal = Helper.extractInt(name_bytes, ref tmp);
				*/
				uint tmp = 0;
				bool allZeroes = false;

				try
				{
					tmp = uint.Parse(s_name);
					allZeroes = true;
				}
				catch(System.Exception ex)
				{
					if(globals.DEBUGGING)
						Console.WriteLine("not a shortname!");
				}

				if(allZeroes)
				{
					uint relOffset = tmp;
					if(globals.DEBUGGING)
						Console.WriteLine("offset into string table is " + relOffset);

					for(int o = 0; o < 8; o++)
					{
						try
						{
							s_name[o] = (char)this.strings[relOffset + o];
						}
						catch(System.Exception ex)
						{
							s_name[o] = (char)0;

							if(globals.DEBUGGING)
								Console.WriteLine(String.Format("error setting char {0} on section name, moving on...", o));
						}
					}
				}
				else
				{
					if(globals.DEBUGGING)
						Console.WriteLine("shortname was not found, section name is " + new string(s_name));
					//Console.WriteLine("the value of the first four bytes was " + headVal + "\n\n");
				}

				#endregion

				if(globals.DEBUGGING)
				{
					Console.WriteLine("name  \t\t\t\t:" + new string(s_name));
					Console.WriteLine("physical address \t\t: " + s_paddr);
					Console.WriteLine("virtual address \t\t: "  + s_vaddr);
					Console.WriteLine("section size  \t\t\t: " + s_size);
					Console.WriteLine("section pointer \t\t: " + s_scnptr);
					Console.WriteLine("relocation pointer \t\t: " + s_relptr);
					Console.WriteLine("line number pointer \t\t: " + s_lnnoptr);
					Console.WriteLine("reloc table entries num \t: " + s_nreloc);
					Console.WriteLine("line number entries num \t: " + s_nlnno);
					Console.WriteLine("flags \t\t\t\t: " + s_flags);
					Console.WriteLine("\n\n");
				}

				byte[] content = new byte[s_size];
				using (FileStream fsSource = new FileStream(this.path, FileMode.Open, FileAccess.Read))
				{
					fsSource.Seek((int)s_scnptr, SeekOrigin.Begin); // skip to the start of the first section header
    				int n = fsSource.Read(content, 0, (int)s_size); // read all section headers
				}

				if(globals.DEBUGGING)
				{
					Console.WriteLine("data is : ");
					foreach(byte bite in content)
					{
						Console.Write(bite.ToString("X2"));
					}
					Console.WriteLine();
				}
				
				COFF_SECTION section = new(new(s_name, s_paddr, s_vaddr, s_size, s_scnptr, s_relptr, s_lnnoptr, s_nreloc, s_nlnno, s_flags), content);

				//
				var relocByte = new byte[Constants.RELOCATION_ENTRY_SIZE * s_nreloc];
				
				using (FileStream fsSource = new FileStream(this.path, FileMode.Open, FileAccess.Read))
				{
					fsSource.Seek(s_relptr, SeekOrigin.Begin); // skip to the table
					int n = fsSource.Read(relocByte, 0, ((int)Constants.RELOCATION_ENTRY_SIZE * (int)s_nreloc)); // read it
				}

				section.relocs = extractRelocations(relocByte, s_nreloc);

				foreach (var reloc in section.relocs)
				{
					
					Console.WriteLine("r_vaddr: " + reloc.r_vaddr + "\tr_symndx: " + reloc.r_symndx + "\tr_type: " + reloc.r_type + "\tSymbol name: " + new string(SymTree[(int)reloc.r_symndx].n_name));
				}
				//

				res.Add(section);

			}

			return res;
		}

		private List<RELOCATION_ENTRY> extractRelocations(byte[] relocsBytes, int s_nreloc)
		{
			int offset = 0;

			List<RELOCATION_ENTRY> entries = new();

			for (int i = 0; i < s_nreloc; i++)
			{
				uint r_vaddr = Helper.extractInt(relocsBytes, ref offset);
				uint r_symndx = Helper.extractInt(relocsBytes, ref offset);
				ushort r_type = Helper.extractUshort(relocsBytes, ref offset);

				RELOCATION_ENTRY entry = new(r_vaddr, r_symndx, r_type);

				entries.Add(entry);
			}

			return entries;
		}
	}
}