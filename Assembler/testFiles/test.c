template <typename T>
std::vector<byte> convertToBytes(const T& value, int sizeInBytes = 0)
{
    std::vector<byte> bytes(sizeInBytes);

    if(sizeInBytes == 1)
    {
        return { value };
    }
        
    auto min = [](size_t a, size_t b)
    {
        return a < b ? a : b;
    };

    if (sizeInBytes == 0 || sizeof(T) <= sizeInBytes) {

        sizeInBytes = min(sizeInBytes, sizeof(T));
        std::memcpy(bytes.data(), &value, sizeInBytes);
        return bytes;
    }

    std::memset(bytes.data(), 0, sizeInBytes);
    std::memcpy(bytes.data() + sizeInBytes - sizeof(T), &value, sizeof(T));

    return bytes;
}

int main(void)
{
    
    return 0;
}