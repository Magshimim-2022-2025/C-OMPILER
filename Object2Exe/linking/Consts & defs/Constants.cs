namespace lInker
{
	public static class Constants
	{
		public const byte SHORT_SIZE = 2;
		public const byte INT_SIZE = 4;
		public const byte LONG_SIZE = 8;
		public const byte SYM_TABLE_ENTRY_SIZE = 18;
		public const byte SECTION_HEADER_SIZE = 40;
		public const byte EXECUTABLE_FILE_HEADER_SIZE = 20;
		public const ushort FILE_FLAGS = 0x303;
		public const byte OPTIONAL_HEADER_SIZE = 96;
		public const ushort HEADER_PADDING = 10; // the final size of headers in the file will be a multiple of HEADER_PADDING
		public const ushort SECTION_PADDING = 100; // the final size of each section will be a multiple of SECTION_PADDING 
	}	

}