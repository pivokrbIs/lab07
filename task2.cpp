#include "header.hpp"

void saveToFile(const std::string& filename, const std::vector<Book>& data)
{
    std::ofstream out(filename);
    if (out.is_open())
    {
        for (auto i : data)
        {
            out << "Author: " << i.Author << '\n';
            out << "Title: " << i.Title << '\n';
            out << "Year: " << i.Year << "\n\n";
        }
    }
    out.close();
}

void loadFromFile(const std::string& filename, std::vector<Book>& outData)
{
    std::ifstream in(filename);
    std::string a;
    Book currentBook;

    if (in.is_open())
    {
        while (in >> a)
        {
            if (a == "Author:") { std::getline(in, currentBook.Author); }
            else if (a == "Title:") { std::getline(in, currentBook.Title); }
            else if (a == "Year:") {
                in >> a;
                currentBook.Year = std::stoi(a);
                outData.push_back(currentBook);
                currentBook = Book();
            }
        }
    }
}