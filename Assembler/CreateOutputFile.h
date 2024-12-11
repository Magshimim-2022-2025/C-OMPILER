#include "SectionLoader.h"


void CreateOutputFile(const std::string fileName, const std::map<std::string, std::vector<byte>>& sections, const std::map<std::string, CoffSymbol>& symbols, const std::vector<CoffRelocation>& relocs, std::vector<std::string> strings);