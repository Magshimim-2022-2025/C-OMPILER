using System.Linq;

namespace lInker
{
	class Linker
	{
		public byte[] link(COFFObjectFile[] input)
		{

			List<byte> res = new();

			// TODO: 
			// merge mergable sections
			// throw errors for undefined stuff
			// create the output file
			// return it's content as bytes

			if(input.Length == 0)
			{
				throw new System.Exception("lInkErr1 - no files passed to linker");
			}

			Dictionary<string, COFF_SECTION> mergedSections = new Dictionary<string, COFF_SECTION>();
			foreach (COFFObjectFile file in input)
			{
				foreach (COFF_SECTION section in file.sections)
				{
					string sectionName = new(section.hdr.s_name);
					if (mergedSections.ContainsKey(sectionName))
					{
						//Console.WriteLine("\nmerging sections! post merge : ");
						// Merge the section with the existing one
						COFF_SECTION mergedSection = mergedSections[sectionName];
						try
						{
							mergedSection = mergedSection.Merge(section);
							mergedSections[sectionName] = mergedSection;
							Console.WriteLine(String.Format("the two {0} sections have been merged! their content and values are now the following: \n", new string(mergedSection.hdr.s_name)));
							Console.WriteLine(mergedSection);	
							Console.WriteLine("\n\n");
						}
						catch(System.Exception ex)
						{
							//Console.WriteLine("couldn't merge sections, probably because " + ex.Message);	
							continue;
						}
						
					}
					else
					{
						// Add the section to the merged sections map
						mergedSections.Add(sectionName, section);
					}
				}
			}

			int dataStart = 0;

			// write the msdos stab
			// write all the headers
			uint sectionSizes = 0;
			List<byte> values = mergedSections.Values.SelectMany(x=>x.content).ToList();

			sectionSizes = (uint)values.Count;
			Console.WriteLine("the bytes of the sections are sized " + sectionSizes);

			long symtableptr = dataStart + Constants.EXECUTABLE_FILE_HEADER_SIZE + Constants.SECTION_HEADER_SIZE * mergedSections.Keys.Count + sectionSizes + 1;
			COFF_FILE_HEADER hdr = new(332, (ushort)mergedSections.Keys.Count, 0, (uint)symtableptr, 0, 0, Constants.FILE_FLAGS);
			
			byte[] writable = Helper.GetWritable(hdr);
			res.AddRange(writable);

			foreach(COFF_SECTION section in mergedSections.Values.ToList())
			{

				// create a new section header for every header in mergedSections
				// only actual problem would be to modify the pAddr, other than that you can pretty much just copy the header in it's entirety
				// don't feel like doing it rn though so see this as a toDo and i'll be leaving for today.

				//COFF_SECTION_HEADER nHdr = new();
			}

			// write the file header created above right after the msdos stab
			// write the rest of the section header

			dataStart = Constants.EXECUTABLE_FILE_HEADER_SIZE + Constants.SECTION_HEADER_SIZE * mergedSections.Keys.Count;
			// write all sections
			// write symbol table
			// write string table
			// end my misery

			return res.ToArray();
		}
	}
}