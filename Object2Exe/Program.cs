namespace lInker
{
	class Entry
	{
		public static void Main(string[] args)
		{
			List<COFFObjectFile> files = new();
			foreach(string filePath in args)
			{
				COFFObjectFile cof = new(filePath);
				cof.parse();

				files.Add(cof);	
			}

			new Linker().link(files.ToArray());
		}
	}
}