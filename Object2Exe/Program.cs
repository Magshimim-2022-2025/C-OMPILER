namespace lInker
{
	class Entry
	{
		public static void Main(string[] args)
		{
			COFFObjectFile cof = new(@"test.o");
			cof.parse();
			
			for(int i = 0; i < cof.sections.Count; i++)
			{
				byte[] lastSectionContent = cof.sections[i].content;
				foreach(byte content in lastSectionContent)
				{
					Console.Write(content.ToString("X2"));
				}
				Console.WriteLine("\n\n");	
			}
			
		}
	}
}