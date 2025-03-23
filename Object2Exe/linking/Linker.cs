using System.Linq;
using System;
using System.Diagnostics.Contracts;
using System.Runtime.InteropServices;
using System.Text;
using System.Runtime.CompilerServices;

namespace lInker
{
	class Linker
	{
		public byte[] link(COFFObjectFile[] input)
		{

			List<byte> res = [];

			Dictionary<string, SYM_TREE_ENTRY> symTree = new();
			Dictionary<string, int> offsets = new();
			Dictionary<string, List<int>> reloc = new();
			Dictionary<string, List<LINKER_DATA_IMAGE_IMPORT_DATA>> descriptors = new();
			Dictionary<string, string> libDllNames = new();
			Dictionary<string, LINKER_DATA_IMPORT_HEADER> libHeaders = new();

			int normalTextSectionSize = 0;
			// TODO: 
			// merge mergable sections - done
			// throw errors for undefined stuff - done
			// create the output file - done
			// return it's content as bytes - done

			if (input.Length == 0)
			{
				throw new System.Exception("lInkErr1 - no files passed to linker");
			}

			#region extract and merge sections

			Dictionary<string, COFF_SECTION> mergedSections = new();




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
							Tuple<COFF_SECTION, int> n_sec = mergedSection.Merge(section);
							mergedSection = n_sec.Item1;
							mergedSections[sectionName] = mergedSection;

							if (sectionName == ".text\0\0\0")
							{
								bool isImportFile = false;
								foreach (COFF_SECTION temp_section in file.sections)
								{
									if (new string(temp_section.hdr.s_name).Contains(".idata"))
									{
										isImportFile = true;
									}
								}
								normalTextSectionSize += isImportFile ? 0 : section.content.Length;
								foreach (RELOCATION_ENTRY entry in section.relocs)
								{
									string entryName = new string(file.SymTree[(int)entry.r_symndx].n_name);
									if (!reloc.ContainsKey(entryName))
									{
										reloc.Add(entryName, new());
									}

									reloc[entryName].Add((int)entry.r_vaddr + n_sec.Item2);
								}
							}

							if (sectionName == ".text\0\0\0")
								offsets.Add(file.filename, n_sec.Item2);

							if (Globals.DEBUGGING)
							{
								Console.WriteLine(String.Format("the two {0} sections have been merged! their content and values are now the following: \n", new string(mergedSection.hdr.s_name)));
								Console.WriteLine(mergedSection);
								Console.WriteLine("\n\n");
							}
						}
						catch (System.Exception)
						{
							//Console.WriteLine("lInkErr4 - couldn't merge sections, probably because " + ex.Message);	
							continue;
						}

					}
					else
					{
						// Add the section to the merged sections map
						mergedSections.Add(sectionName, section);

						if (sectionName == ".text\0\0\0")
						{
							COFF_SECTION_HEADER idataHdr = new(['.', 'i', 'd', 'a', 't', 'a', '\0', '\0'], 0, 0, 0, 0, 0, 0, 0, 0, 0);
							mergedSections.Add(".idata\0\0", new(idataHdr, [0]));
							normalTextSectionSize += mergedSections[".text\0\0\0"].content.Length;
							foreach (RELOCATION_ENTRY entry in section.relocs)
							{
								if (!reloc.ContainsKey(new string(file.SymTree[(int)entry.r_symndx].n_name)))
								{
									reloc.Add(new string(file.SymTree[(int)entry.r_symndx].n_name), new());
								}

								reloc[new string(file.SymTree[(int)entry.r_symndx].n_name)].Add((int)entry.r_vaddr);
							}
						}
					}
				}
			}

			#endregion

			#region extract symtable		

			uint offset = 0;
			foreach (COFFObjectFile file in input)
			{
				foreach (SYM_TREE_ENTRY entry in file.SymTree)
				{
					string sectName = "";
					int index = 0;
					string entryName = new string(entry.n_name);
					if (entry.n_scnum != 0 && entry.n_scnum != 65534 && entry.n_scnum < file.sections.Count + 1)
					{
						// if theres a definition, change it from the local file to the global file defs
						if (Globals.DEBUGGING)
						{
							Console.WriteLine("running on symbol " + entryName);
							Console.WriteLine(String.Format("attempting to get section in location {0}, max is {1}", entry.n_scnum, file.sections.Count));
						}


						sectName = new string(file.sections[entry.n_scnum - 1].hdr.s_name);
						index = Helper.KeyToIndex(mergedSections, sectName);

						if (sectName == ".text\0\0\0")
						{
							try
							{
								offset = (uint)offsets[file.filename];
							}
							catch (Exception ex)
							{
								// we are in the first file, it was not chained to anything thus offset is zero and its not in the offsets table
								offset = 0;
								if (Globals.DEBUGGING)
									Console.WriteLine(ex);
							}
						}

						if (Globals.DEBUGGING)
							Console.WriteLine("got new index, it's " + index);

					}

					// TODO for symbol changing location due to file joining
					// create a table for offset for file name
					// update file name when encountered while looping over symbols
					// update based on file name offset

					if (symTree.ContainsKey(entryName))
					{
						// if the current symbol is not defined yet and we have a definition
						if ((symTree[entryName].n_scnum == 0 || symTree[entryName].n_scnum == 0) && index != 0)
						{
							symTree[entryName] = new(
								entry.n_name,
								entry.n_value + offset,
							 	(ushort)index,
							 	entry.n_type,
							 	entry.n_sclass,
							 	(byte)((byte)entry.n_numaux + (byte)symTree[entryName].n_numaux)
							);
							if (Globals.DEBUGGING)
								Console.WriteLine("old section index was " + entry.n_scnum + " and the new index is " + index);
						}
					}
					else
					{
						Console.WriteLine("adding symbol " + entryName);

						Console.WriteLine(entry);

						if (entry.n_scnum != 65534 && entry.n_type != 0)
							symTree.Add(entryName, entry);
					}
				}
			}

			#endregion

			#region extract string table
			List<byte> chars = [];
			int charSizeCount = 0;
			foreach (COFFObjectFile file in input)
			{
				foreach (char ch in file.strings)
				{
					chars.Add((byte)ch);
				}
				charSizeCount += file.strings.Length;
			}

			#endregion

			#region extract iData info

			foreach (COFFObjectFile file in input)
			{
				string dllName = "";
				Dictionary<string, byte[]> data = new();
				LINKER_DATA_IMAGE_IMPORT_DATA? id = null;
				string libShortCode = "";
				bool isLibSection = false;
				try
				{
					Console.WriteLine(file.path);

					int nameEnd = file.path.LastIndexOf('s');
					int nameStart = file.path.LastIndexOf("/") + 1;
					libShortCode = file.path.Substring(nameStart == -1 ? 0 : nameStart, nameEnd - nameStart);
					isLibSection = libShortCode.Length > 3 ? true : false;
					if (isLibSection)
						Console.WriteLine("library shortCode : " + libShortCode);
				}
				catch (Exception ex)
				{
					libShortCode = "UNKNOWN";
					Console.WriteLine("could not find lib shortname");
					//Console.WriteLine(ex);
				}

				foreach (COFF_SECTION sect in file.sections)
				{
					string name = new String(sect.hdr.s_name);
					if (name.Contains("idata") && id == null)
					{
						Console.WriteLine(name);
						int fragmentId = int.Parse(name.Replace(".idata$", ""));
						fragmentId -= 4;

						foreach (RELOCATION_ENTRY relocation in sect.relocs)
						{
							Helper.PrintReloc(relocation, file.SymTree);
						}

						Console.WriteLine("len(" + name + "):\t" + sect.content.Length);

						data.Add("" + fragmentId, sect.content);
					}
				}

				if (!isLibSection)
				{
					if (data.ContainsKey("3") && data.Count == 3)
					{
						foreach (string key in data.Keys.ToArray())
							Console.WriteLine(key);
						dllName = System.Text.Encoding.Default.GetString(data["3"].Take(data["3"].Length).ToArray());
						Console.WriteLine("DLL name is " + dllName);

						int startIndex = file.path.LastIndexOf("/") + 1;
						libShortCode = file.path.Substring(startIndex, (file.path.LastIndexOf('.') - 1) - startIndex);
						Console.WriteLine("the shortcode for the library trailer file is : " + libShortCode);

						libDllNames.Add(libShortCode, dllName);
					}
					else if (data.ContainsKey("-2"))
					{
						int startIndex = file.path.LastIndexOf("/") + 1;
						libShortCode = file.path.Substring(startIndex, (file.path.LastIndexOf('.') - 1) - startIndex);

						Console.WriteLine("the shortcode for the library header file is : " + libShortCode);
						libHeaders.Add(libShortCode, new(data["-2"]));
					}
				}


				if (data.Count == 4)
				{
					//this is under no circumctence the best way to do this.
					int a = 0, b = 0, c = 0, d = 0;


					// assuming format #3, when object files use other formats the code will not work
					// we might have to implement logic for format #1 as well if we wish to add the header
					string name = System.Text.Encoding.Default.GetString(data["2"].Skip(2).Take(data["2"].Length - 4).ToArray());
					uint hint = Helper.ExtractInt(data["2"], ref c);
					uint dllHead = Helper.ExtractInt(data["3"], ref d);
					uint importAddressTablePtr = Helper.ExtractInt(data["0"], ref a);
					uint importAddressTableFunctionPtr = Helper.ExtractInt(data["1"], ref b);

					id = new LINKER_DATA_IMAGE_IMPORT_DATA(importAddressTablePtr, importAddressTableFunctionPtr, hint, name, dllHead);
					if (!descriptors.ContainsKey(libShortCode))
						descriptors.Add(libShortCode, new() { id.Value });
					else
						descriptors[libShortCode].Add(id.Value);

					Console.WriteLine("Added a image import descriptor");
					Console.WriteLine(id.Value.ToString());
				}
			}



			#endregion


			int dataStart = 0;

			// write the msdos stub
			#region writing the stub 

			res.AddRange([0x4D, 0x5A, 0x90, 00, 0x03, 00, 00, 00, 0x04, 00, 00, 00, 0xFF, 0xFF, 00, 00, 0xB8, 00, 00, 00, 00, 00, 00, 00, 0x40, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 0x80, 00, 00, 00, 0x0E, 0x1F, 0xBA, 0x0E, 00, 0xB4, 0x09, 0xCD, 0x21, 0xB8, 0x01, 0x4C, 0xCD, 0x21, 0x54, 0x68, 0x69, 0x73, 0x20, 0x70, 0x72, 0x6F, 0x67, 0x72, 0x61, 0x6D, 0x20, 0x63, 0x61, 0x6E, 0x6E, 0x6F, 0x74, 0x20, 0x62, 0x65, 0x20, 0x72, 0x75, 0x6E, 0x20, 0x69, 0x6E, 0x20, 0x44, 0x4F, 0x53, 0x20, 0x6D, 0x6F, 0x64, 0x65, 0x2E, 0x0D, 0x0D, 0x0A, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00]);
			res.AddRange([80, 69, 0, 0]);

			#endregion


			#region creating idata section
			List<byte> idataSectionContent = new();

			Dictionary<string, int> headerLocations = new();
			Dictionary<string, int> nameLocation = new();
			Dictionary<string, int> functionToTableOffset = new();
			Dictionary<string, int> idataRelocs = new();
			int currLoc = 0;

			int sectionLocation = (res.Count + Constants.SECTION_HEADER_SIZE * mergedSections.Keys.Count + Constants.OPTIONAL_HEADER_SIZE) + mergedSections[".text\0\0\0"].content.Length + 0x14;

			// write import headers
			//foreach (KeyValuePair<string, LINKER_DATA_IMPORT_HEADER> libHdr in libHeaders) 
			//{
			//	idataSectionContent.AddRange(libHdr.Value.content);
			//	headerLocations.Add(libHdr.Key, currLoc);

			//	idataRelocs.Add("idata$4", currLoc);
			//	idataRelocs.Add("bmsvcrt_", currLoc + 12); // replace with generic library name
			//	idataRelocs.Add("idata$5", currLoc + 16);
			//	currLoc = currLoc += 20;
			//}

			// write import names
			foreach (KeyValuePair<string, List<LINKER_DATA_IMAGE_IMPORT_DATA>> libHdr in descriptors)
			{
				idataSectionContent.AddRange([.. Encoding.UTF8.GetBytes(libDllNames[libHdr.Key]), 0]);
				nameLocation.Add(libHdr.Key, currLoc);
				currLoc += libDllNames[libHdr.Key].Length;
			}

			currLoc = idataSectionContent.Count;

			// creating the IDT
			// creating the ILT
			// creating the hintName table
			// creating the IAT
			// recreating the section

			const int IDTSize = 20;

			int namesSize = 0, namesCount = 0;

			// get size of names
			foreach (KeyValuePair<string, List<LINKER_DATA_IMAGE_IMPORT_DATA>> import in descriptors)
			{
				foreach (LINKER_DATA_IMAGE_IMPORT_DATA data in import.Value)
				{
					namesSize += data.name.Length;
					namesCount++;
				}
			}

			List<byte> ILTable = new();


			// IMAGE DIRECTORY TABLE
			for (int i = 0; i < descriptors.Count; i++)
			{
				idataSectionContent.AddRange(Helper.GetWritable(sectionLocation + IDTSize * (descriptors.Count - i + 1) + 0xD)); // ILT offset
				idataSectionContent.AddRange([0, 0, 0, 0, 0, 0, 0, 0]); // timestamp, forwarder chain
				idataSectionContent.AddRange(Helper.GetWritable(sectionLocation + nameLocation[descriptors.Keys.ToList()[i]])); // dllName offset
				idataSectionContent.AddRange(Helper.GetWritable(sectionLocation + (7 * namesCount) + 0x12 + namesSize + IDTSize * (descriptors.Count - i + 1))); // IAT offset
			}

			idataSectionContent.AddRange([0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]); // null entry


			// ILT entry is 4 bytes, skip the ILT tables
			int hintNameTableRVA = idataSectionContent.Count + 4 * namesCount;
			int lookupTableLocation = idataSectionContent.Count;
			int currOffset = 0;

			// IMAGE LOOKUP TABLE
			for (int i = 0; i < descriptors.Count; i++)
			{
				foreach (LINKER_DATA_IMAGE_IMPORT_DATA entry in descriptors[descriptors.Keys.ToList()[i]])
				{
					ILTable.AddRange(Helper.GetWritable((uint)((sectionLocation + hintNameTableRVA + 4) & 0xEFFF)));
					hintNameTableRVA += (entry.name.Length + 2) + 1;
					functionToTableOffset.Add(entry.name, currOffset);

					currOffset += 4;
				}
				ILTable.AddRange([0, 0, 0, 0]);
				currOffset += 4;
			}

			idataSectionContent.AddRange(ILTable);

			// HINT NAME TABLE
			foreach (KeyValuePair<string, List<LINKER_DATA_IMAGE_IMPORT_DATA>> import in descriptors)
			{
				foreach (LINKER_DATA_IMAGE_IMPORT_DATA data in import.Value)
				{
					idataSectionContent.AddRange(Helper.GetWritable((short)data.hint));
					idataSectionContent.AddRange([.. Encoding.UTF8.GetBytes(data.name), 0]);
					currOffset += data.name.Length + 3;
				}
				idataSectionContent.Add(0);
				currOffset++;
			}


			int offsetOfIAT = idataSectionContent.Count;

			// IMPORT ADDRESS TABLE
			idataSectionContent.AddRange(ILTable);

			foreach (KeyValuePair<string, int> newLocation in functionToTableOffset)
			{
				functionToTableOffset[newLocation.Key] = newLocation.Value + offsetOfIAT + Constants.IMAGE_BASE;
			}


			mergedSections[".idata\0\0"] = new COFF_SECTION(new(['.', 'i', 'd', 'a', 't', 'a', '\0', '\0'], 0, 0, (uint)idataSectionContent.Count, 0, 0, 0, 0, 0, 1613758496), idataSectionContent.ToArray());

			#endregion


			#region writing the actual file content to the file

			dataStart += res.Count;

			byte[] content = mergedSections[".text\0\0\0"].content;

			#region handling relocs
			foreach (KeyValuePair<string, List<int>> pair in reloc)
			{
				foreach (int num in pair.Value)
				{
					try
					{
						byte[] bytes = BitConverter.GetBytes(symTree[pair.Key].n_value - num - 4);

						content[num] = bytes[0];
						content[num + 1] = bytes[1];
						content[num + 2] = bytes[2];
						content[num + 3] = bytes[3];
					}

					catch (Exception ex)
					{
						string fixedKey = new string(pair.Key.Skip(pair.Key.IndexOf("_") + 1).TakeWhile((char ch) => { return ch != '\0'; }).ToArray());
						Console.WriteLine(fixedKey);
						if (fixedKey[1] == '_')
						{
							fixedKey = new string(fixedKey.Skip(fixedKey.IndexOf("_") + 1).TakeWhile((char ch) => { return ch != '\0'; }).ToArray());
						}

						if (functionToTableOffset.ContainsKey(fixedKey))
						{
							Console.WriteLine("offset is " + (normalTextSectionSize - num));
							Console.WriteLine(sectionLocation);
							byte[] bytes = BitConverter.GetBytes((functionToTableOffset[fixedKey] - mergedSections[".text\0\0\0"].content.Length - 3 - num - Constants.IMAGE_BASE));
							content = [.. content.Take(num), .. bytes, .. content.Skip(num + 4)];
						}
						else if (fixedKey == ".idata$5")
						{
							Console.WriteLine("offset is " + (functionToTableOffset.ToArray()[0].Value + sectionLocation));
							byte[] bytes = BitConverter.GetBytes(functionToTableOffset.ToArray()[0].Value + sectionLocation);
							content = [.. content.Take(num), .. bytes, .. content.Skip(num + 4)];
						}
						else if (fixedKey == ".rdata")
						{
							int tmp = 0;
							int newOffset = sectionLocation + mergedSections[".idata\0\0"].content.Length + Constants.IMAGE_BASE + (int)Helper.ExtractInt(content.Skip(num).Take(4).ToArray(), ref tmp);
							Console.WriteLine("offset is " + newOffset);
							byte[] bytes = BitConverter.GetBytes(newOffset);
							content = [.. content.Take(num), .. bytes, .. content.Skip(num + 4)];
						}
						else if (fixedKey == ".data")
						{
							Console.WriteLine("doing relocation for data section");
							int tmp = 0;
							byte[] bytes = BitConverter.GetBytes(sectionLocation + mergedSections[".idata\0\0"].content.Length + Constants.IMAGE_BASE + (int)Helper.ExtractInt(content.Skip(num).Take(4).ToArray(), ref tmp));
							content = [.. content.Take(num), .. bytes, .. content.Skip(num + 4)];
						}
						else
							Console.WriteLine(ex.Data);
					}
				}
			}
			#endregion
			mergedSections[".text\0\0\0"] = new(mergedSections[".text\0\0\0"].hdr, content);

			// merge all content bytes into a single list
			uint sectionSizes = 0;
			List<byte> values = mergedSections.Values.SelectMany(x => x.content).ToList();

			// get the length of that list ( all content ) and print it to the screen
			sectionSizes = (uint)values.Count;

			if (Globals.DEBUGGING)
				Console.WriteLine("the bytes of the sections are sized " + sectionSizes);


			// create the file header
			long symtableptr = dataStart + Constants.EXECUTABLE_FILE_HEADER_SIZE + Constants.OPTIONAL_HEADER_SIZE + Constants.SECTION_HEADER_SIZE * mergedSections.Keys.Count + sectionSizes + 1;
			COFF_FILE_HEADER hdr = new(332, (ushort)mergedSections.Keys.Count, 0, (uint)symtableptr, (uint)symTree.Keys.Count, Constants.OPTIONAL_HEADER_SIZE, Constants.FILE_FLAGS);
			dataStart += Constants.EXECUTABLE_FILE_HEADER_SIZE;


			// write the file header to a table
			byte[] writable = Helper.GetWritable(hdr);
			res.AddRange(writable);



			if (Globals.DEBUGGING)
			{
				foreach (string key in mergedSections.Keys)
				{
					Console.WriteLine(key);
					Console.WriteLine(key.Length);
				}
			}

			uint sizeOfHeaders = (uint)(dataStart + Constants.SECTION_HEADER_SIZE * mergedSections.Keys.Count + Constants.OPTIONAL_HEADER_SIZE);
			uint sizeOfImage = (uint)((sizeOfHeaders + sectionSizes + chars.Count));

			uint codeSize = mergedSections[".text\0\0\0"].hdr.s_size;
			uint dataSize = mergedSections[".data\0\0\0"].hdr.s_size;

			//mergedSections[".text"] = mergedSections[".text\0\0\0"];
			//mergedSections[".text\0\0\0"] = mergedSections[".idata\0\0"];
			//mergedSections[".idata\0\0"] = mergedSections[".text"];
			//mergedSections.Remove(".text");

			Console.WriteLine("attempting to get stuff");

			Console.WriteLine(symTree.Count);

			foreach (KeyValuePair<string, SYM_TREE_ENTRY> entry in symTree)
			{
				Console.WriteLine("Entry : ");
				Console.WriteLine(entry.Key);
			}

			uint dataSectionStartLocation = (uint)(dataStart + Constants.OPTIONAL_HEADER_SIZE + Constants.SECTION_HEADER_SIZE * mergedSections.Keys.Count) + symTree["_main\0\0\0"].n_value;

			COFF_OPT_HEADER opthdr = new(0x10b, 1, 0, codeSize, dataSize, 0, dataSectionStartLocation, dataSectionStartLocation, 0, 0x400000, Constants.FILE_PADDING, Constants.SECTION_PADDING, 4, 0, 1, 0, 4, 0, 0, sizeOfImage, sizeOfHeaders, 0, 3, 0, 0x200000, 0x1000, 0x100000, 0x1000, 0, 16);
			writable = Helper.GetWritable(opthdr);
			res.AddRange(writable);

			#region adding the RVAs and Sizes table
			byte[] emptyEntry = Helper.GetWritable((long)0);
			int idataStart = dataStart + Constants.OPTIONAL_HEADER_SIZE + Constants.SECTION_HEADER_SIZE * mergedSections.Keys.Count + mergedSections[".text\0\0\0"].content.Length;
			int IATSize = (descriptors.Count() + 1) * IDTSize;

			res.AddRange(emptyEntry);
			res.AddRange(Helper.GetWritable((int)(currLoc + idataStart)));
			res.AddRange(Helper.GetWritable((int)IATSize)); // ADD THE IDT table
			for (int i = 0; i < 10; i++) { res.AddRange(emptyEntry); }
			res.AddRange(Helper.GetWritable((int)(idataStart + offsetOfIAT)));
			res.AddRange(Helper.GetWritable((int)IATSize)); // ADD THE IAT table		
			for (int i = 0; i < 3; i++) { res.AddRange(emptyEntry); }
			#endregion

			dataStart += Constants.OPTIONAL_HEADER_SIZE;


			//			res.AddRange([0x0B, 0x01]);

			// set the start of the data to be after the section headers
			dataStart += Constants.SECTION_HEADER_SIZE * mergedSections.Keys.Count;

			// create and write all the section headers
			foreach (COFF_SECTION section in mergedSections.Values.ToList())
			{
				// create a new section header for every header in mergedSections
				// then add it to the bytes
				long scnptr = dataStart;

				Console.Write(" ");

				if (section.hdr.s_name == ".text\0\0\0".ToCharArray())
				{
					foreach (KeyValuePair<string, List<int>> relocAddresses in reloc)
					{
						Console.WriteLine("oops!");
					}
				}

				COFF_SECTION_HEADER nHdr = new(section.hdr.s_name, section.hdr.s_size, (uint)scnptr, section.hdr.s_size, (uint)scnptr, 0, 0, 0, 0, section.hdr.s_flags);
				res.AddRange(Helper.GetWritable(nHdr));
				dataStart += (int)section.hdr.s_size;
			}

			// write the section content
			res.AddRange(values);


			// write the symbol table
			foreach (KeyValuePair<string, SYM_TREE_ENTRY> entry in symTree)
			{
				// this is extremely specific and I do not remember what the problem here is, it works though so do not touch
				if (entry.Value.n_scnum == 0 && entry.Value.n_type == 32 && !new string(entry.Value.n_name).Equals("___main"))
				{
					/*throw new System.Exception*/
					Console.WriteLine(String.Format("lInkErr3 - symbol is not defined for symbol {0}", new string(entry.Value.n_name)));
					Globals.COULD_NOT_FINISH = true;
				}

				if (Globals.DEBUGGING)
					Console.WriteLine("" + new string(entry.Value.n_name) + "\t\t-\t" + entry.Value.n_value + "\t\t-\t" + entry.Value.n_scnum);
				res.AddRange(Helper.GetWritable(entry.Value));
				dataStart += 18;
			}

			// TODO: ~ due date - EVNTUALLY
			// parse shortnames properly - really not needed
			// fix shortnames and string offsets changing due to linking and string tables moving - eventually would happen, also does not matter

			// write the string table
			res.AddRange(BitConverter.IsLittleEndian ? BitConverter.GetBytes(charSizeCount) : BitConverter.GetBytes(charSizeCount).Reverse());
			res.AddRange(chars);

			#endregion

			if (!Globals.COULD_NOT_FINISH)
			{
				using (var fs = new FileStream("output.exe", FileMode.Create, FileAccess.Write))
				{
					fs.Write(res.ToArray(), 0, res.Count);
				}
				return res.ToArray();
			}
			else
			{
				Console.WriteLine("linker could not finish it's job");
				return new byte[0];
			}
		}
	}
}