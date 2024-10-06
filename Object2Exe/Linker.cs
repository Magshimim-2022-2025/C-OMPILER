namespace lInker
{
	class Linker
	{
		public byte[] link(COFFObjectFile[] input)
		{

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
						Console.WriteLine("\nmerging sections! post merge : ");
						// Merge the section with the existing one
						COFF_SECTION mergedSection = mergedSections[sectionName];
						mergedSection.Merge(section);
						Console.WriteLine(mergedSection);
					}
					else
					{
						// Add the section to the merged sections map
						mergedSections.Add(sectionName, section);
					}
				}
			}

			return new byte[4];
		}
	}
}