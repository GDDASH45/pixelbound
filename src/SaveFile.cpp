#include "SaveFile.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>

SaveFile::SaveFile(const std::string& filename)
    : filename(filename)
{
}

bool SaveFile::create()
{
    std::ofstream file(filename);
    return file.good();
}

bool SaveFile::exists() const
{
    return std::filesystem::exists(filename);
}

bool SaveFile::remove()
{
    return std::filesystem::remove(filename);
}

bool SaveFile::write(const std::string& data)
{
    std::ofstream file(filename);

    if (!file.is_open())
        return false;

    file << data;
    return file.good();
}

std::string SaveFile::read() const
{
    std::ifstream file(filename);

    if (!file.is_open())
        return {};

    return std::string(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );
}

const std::string& SaveFile::getFilename() const
{
    return filename;
}
