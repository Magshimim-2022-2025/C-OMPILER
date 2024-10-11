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
			#region writing the stab 

			// ToDo: figure out what to do here

			#endregion

			#region writing the actual file content to the file

			// merge all content bytes into a single list
			uint sectionSizes = 0;
			List<byte> values = mergedSections.Values.SelectMany(x=>x.content).ToList();

			// get the length of that list ( all content ) and print it to the screen
			sectionSizes = (uint)values.Count;
			Console.WriteLine("the bytes of the sections are sized " + sectionSizes);

			// create the file header
			long symtableptr = dataStart + Constants.EXECUTABLE_FILE_HEADER_SIZE + Constants.SECTION_HEADER_SIZE * mergedSections.Keys.Count + sectionSizes + 1;
			COFF_FILE_HEADER hdr = new(332, (ushort)mergedSections.Keys.Count, 0, (uint)symtableptr, 0, 0, Constants.FILE_FLAGS);
			dataStart += Constants.EXECUTABLE_FILE_HEADER_SIZE;

			// write the file header to a table
			byte[] writable = Helper.GetWritable(hdr);
			res.AddRange(writable);

			// set the start of the data to be after the section headers
			dataStart += Constants.SECTION_HEADER_SIZE * mergedSections.Keys.Count;

			// create and write all the section headers
			foreach(COFF_SECTION section in mergedSections.Values.ToList())
			{

				// create a new section header for every header in mergedSections
				// then add it to the bytes
				long scnptr = dataStart;

				COFF_SECTION_HEADER nHdr = new(section.hdr.s_name, 0, 0, section.hdr.s_size, (uint)scnptr, 0, 0, 0, 0, section.hdr.s_flags);
				res.AddRange(Helper.GetWritable(nHdr));
				dataStart += (int)section.hdr.s_size;
			}

			// write the section content
			res.AddRange(values);
			
			// TODO: ~ due date - 14.10
			// write symbol table
			// write string table

			#endregion

			return res.ToArray();
		}
	}
}