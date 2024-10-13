namespace lInker
{
	class Entry
	{
		public static void Main(string[] args)
		{
			List<COFFObjectFile> files = new();

			foreach(string filePath in args)
			{
				if(filePath[0] != '-')
				{
					COFFObjectFile cof = new(filePath);
					cof.parse();

					files.Add(cof);					
				}
	
			}

			foreach(string arg in args)
			{
				if(arg == "-v")
				{
					Console.WriteLine("please make sure you intended to enable verbose mode and you 100% understand what you are doing, there is going to be a lot of text in the screen soon, do your best to follow along and only read what you need. \n\npress any key to continue...");
					Console.ReadKey();

					globals.DEBUGGING = true;
				}
			}

			new Linker().link(files.ToArray());
		}
	}
}