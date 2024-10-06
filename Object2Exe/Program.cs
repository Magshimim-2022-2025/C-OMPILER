namespace lInker
{
	class Entry
	{
		public static void Main(string[] args)
		{
			COFFObjectFile cof = new(@"test.o"), cof2 = new(@"test1.o");
			cof.parse();
			cof2.parse();


			new Linker().link([cof, cof2]);

		}
	}
}