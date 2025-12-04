#include "header.hpp"

void saveToFile(const std::string& filename, const std::vector<std::string>& data)
{
    std::ofstream out(filename);
    if (out.is_open())
    {
        for (auto i : data) out << i << ' ';
    }
    out.close();
}

void loadFromFile(const std::string& filename, std::vector<std::string>& outData)
{
    std::ifstream in(filename);
    if (in.is_open()) {
        std::string a;
        while (in >> a) outData.push_back(a);
    }
    in.close();
}