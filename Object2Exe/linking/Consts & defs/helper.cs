using System.Runtime.InteropServices;

namespace lInker
{
	class Helper
	{
		public static uint ExtractInt(byte[] src, ref int offset)
		{
			uint temp = BitConverter.ToUInt32(src.Skip(offset).Take(Constants.LONG_SIZE).ToArray(), 0);
			offset += Constants.INT_SIZE;
			return temp;
		}

		public static ushort ExtractUshort(byte[] src, ref int offset)
		{
			ushort temp = BitConverter.ToUInt16(src.Skip(offset).Take(Constants.SHORT_SIZE).ToArray(), 0);
			offset += Constants.SHORT_SIZE;
			return temp;
		}

		public static int KeyToIndex(Dictionary<string, COFF_SECTION> dict, string name)
		{
			int counter = 1;

			// loop over the entire dict, looking for our name
			foreach(KeyValuePair<string, COFF_SECTION> entry in dict)
			{
    			if(entry.Key == name)
    			{
    				return counter; // found it! return it as a one based index
    			}

				counter++;
			}
			return 0; // not found - clearly not defined :)
		}

		#region parsing writeable bytes from our headers

		public static byte[] GetWritable(COFF_SECTION_HEADER obj)
		{
			byte[] res = new byte[Constants.SECTION_HEADER_SIZE];
			byte[] name = new byte[8];
			byte[] phyAddr = BitConverter.GetBytes(obj.s_paddr);
			byte[] virAddr = BitConverter.GetBytes(obj.s_vaddr);
			byte[] size = BitConverter.GetBytes(obj.s_size);
			byte[] scnptr = BitConverter.GetBytes(obj.s_scnptr);
			byte[] relptr = BitConverter.GetBytes(obj.s_relptr);
			byte[] lnnoptr = BitConverter.GetBytes(obj.s_lnnoptr);
			byte[] nreloc = BitConverter.GetBytes(obj.s_nreloc);
			byte[] nlnno = BitConverter.GetBytes(obj.s_nlnno);
			byte[] flags = BitConverter.GetBytes(obj.s_flags);

			for(int i = 0; i < 8; i++)
			{
				name[i] = (byte)obj.s_name[i];
			}

			res = [..name, ..phyAddr, ..virAddr, ..size, ..scnptr, ..relptr, ..lnnoptr, ..nreloc, ..nlnno, ..flags];
			return res;
		}

		public static byte[] GetWritable(SYM_TREE_ENTRY obj)
		{
			byte[] res = new byte[Constants.SYM_TABLE_ENTRY_SIZE];
			
			byte[] name = new byte[8];
			byte[] Value = BitConverter.GetBytes(obj.n_value);
			byte[] scnum = BitConverter.GetBytes(obj.n_scnum);
			byte[] type = BitConverter.GetBytes(obj.n_type);
			byte sclass = obj.n_sclass;
			byte numaux = obj.n_numaux;
	

			for(int i = 0; i < 8; i++)
			{
				name[i] = (byte)obj.n_name[i];
			}

			res = [..name, ..Value, ..scnum, ..type, sclass, numaux];
			return res;
		}


		public static void PrintReloc(RELOCATION_ENTRY reloc, List<SYM_TREE_ENTRY> symTree)
		{
			Console.WriteLine("r_vaddr: " + reloc.r_vaddr + "\tr_symndx: " + reloc.r_symndx + "\tr_type: " + reloc.r_type + "\tSymbol name: " + new string(symTree[(int)reloc.r_symndx].n_name));
		}


		// DOES NOT WORK WHEN CHAR[]s ARE PRESENT BECAUSE CHARS ARE STUPID, PLEASE CREATE A EXPLICIT DEFINITION FOR THESE CASES...
		public static byte[] GetWritable<T>(T obj)
		{
			// look, I have no idea what I just did here or why it works but it does so please don't touch it
			
			int size = Marshal.SizeOf(obj);	// get the size of the struct
			byte[] res = new byte[size]; // make a byte[] of that size

			unsafe
			{
				// turn the object to an unsafe byte* (byte[])
				T* objPtr = &obj;
				byte* objBytesRef = (byte*) objPtr;	
				
				// read to bytes back to the safe, managed array
				for(byte i = 0; i < size; i++)
				{
					res[i] = *(objBytesRef + i);
				}
			}
			
			#region debugging output
			
			if(Globals.DEBUGGING)
			{
				Console.Write("your object as bytes : ");
				foreach(byte bite in res)
				{
					Console.Write(bite.ToString("X2"));
				}

				Console.Write("\n");
				Console.WriteLine("the size of it is " + size +" bytes");
			}

			#endregion

			// return the bytes in the safe, managed array
			return res;
		}


		#endregion
	}
}