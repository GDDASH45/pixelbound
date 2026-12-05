#pragma once

#include <string>

class SaveFile
{
public:
    explicit SaveFile(const std::string& filename);

    bool create();
    bool exists() const;
    bool remove();

    bool write(const std::string& data);
    std::string read() const;

    const std::string& getFilename() const;

private:
    std::string filename;
};
