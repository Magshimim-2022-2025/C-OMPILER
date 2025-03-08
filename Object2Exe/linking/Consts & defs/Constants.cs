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
		public const byte OPTIONAL_HEADER_SIZE = 224;
		public const int IMAGE_BASE = 0x400000;
		public const ushort FILE_PADDING = 1; // this should be set to PAGE SIZE
		public const ushort SECTION_PADDING = 1; // the final size of each section will be a multiple of SECTION_PADDING 

		public const int RELOCATION_ENTRY_SIZE = 10;

		public const string FILE_REGEX = @".*\.o$";
	}	

}