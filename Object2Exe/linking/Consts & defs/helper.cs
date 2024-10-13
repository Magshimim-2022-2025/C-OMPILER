using System.Runtime.InteropServices;

namespace lInker
{
	class Helper
	{
		public static uint extractInt(byte[] src, ref int offset)
		{
			uint temp = BitConverter.ToUInt32(src.Skip(offset).Take(Constants.LONG_SIZE).ToArray(), 0);
			offset += Constants.INT_SIZE;
			return temp;
		}

		public static ushort extractUshort(byte[] src, ref int offset)
		{
			ushort temp = BitConverter.ToUInt16(src.Skip(offset).Take(Constants.SHORT_SIZE).ToArray(), 0);
			offset += Constants.SHORT_SIZE;
			return temp;
		}

		public static int keyToIndex(Dictionary<string, COFF_SECTION> dict, string name)
		{
			int counter = 1;

			// loop over the entire dict, looking for our name
			foreach(KeyValuePair<string, COFF_SECTION> entry in dict)
			{
    			if(entry.Key == name)
    			{
    				return counter; // found it! return it as a one based index
    			}

				counter++;
			}
			return 0; // not found - clearly not defined :)
		}

		#region parsing writeable bytes from our headers

		public static byte[] GetWritable<T>(T obj)
		{
			// look, I have no idea what I just did here or why it works but it does so please don't touch it
			
			int size = Marshal.SizeOf(obj);	// get the size of the struct
			byte[] res = new byte[size]; // make a byte[] of that size

			unsafe
			{
				// turn the object to an unsafe byte* (byte[])
				T* objPtr = &obj;
				byte* objBytesRef = (byte*) objPtr;	
				
				// read to bytes back to the safe, managed array
				for(byte i = 0; i < size; i++)
				{
					res[i] = *(objBytesRef + i);
				}
			}
			
			#region debugging output
			
			if(globals.DEBUGGING)
			{
				Console.Write("your object as bytes : ");
				foreach(byte bite in res)
				{
					Console.Write(bite.ToString("X2"));
				}

				Console.Write("\n");
				Console.WriteLine("the size of it is " + size +" bytes");
			}
			
			#endregion

			// return the bytes in the safe, managed array
			return res;
		}


		#endregion
	}
}