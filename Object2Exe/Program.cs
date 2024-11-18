using System.IO;
using System.Text.RegularExpressions;


namespace lInker
{
	class Entry
	{
		public static void Main(string[] args)
		{
			List<COFFObjectFile> files = new();

			foreach(string arg in args)
			{
				if(arg == "-v" || arg == "--v")
				{
					Console.WriteLine("please make sure you intended to enable verbose mode and you 100% understand what you are doing, there is going to be a lot of text in the screen soon, do your best to follow along and only read what you need. \n\npress any key to continue...");
					Console.ReadKey();

					Globals.DEBUGGING = true;
				}
			}

			Func<string, int> addFile = filePath => 
			{				
				COFFObjectFile cof = new(filePath);		
				cof.parse();

				files.Add(cof);
				return 0;
			};


			Regex fileNameRegex = new Regex(Constants.FILE_REGEX, RegexOptions.IgnoreCase);

			foreach(string filePath in args)
			{
				if(filePath[0] != '-')
				{
					// if a single file was passed process it, otherwise if a dir was passed parse all O files in the directory
					if(!Directory.Exists(filePath))
					{
						addFile(filePath);
					}	
					else
					{
						string[] fileNames = Directory.GetFiles(filePath);

						foreach(string file in fileNames)
						{
							Match hit = fileNameRegex.Match(file);
							if(hit.Success)
							{
								addFile(file);
							}
						}
					}		
				}
			}


			new Linker().link(files.ToArray());

			if(!Globals.COULD_NOT_FINISH)
			{
				Console.WriteLine("your executable has been created!");
			}
		}
	}
}