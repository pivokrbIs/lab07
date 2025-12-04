#include "header.hpp"

void saveToFile(const std::string& filename, const Groups& groups)
{
    std::ofstream out(filename);
    if (out.is_open())
    {
        for (auto &[groupID, studentID]: groups) {
            out << "Group " << groupID << '\n';
            for (auto &[Name,Year,RecordBook] : studentID)
            {
                out << "Name: " << Name << '\n';
                out << "Year: " << Year << '\n';
                out << "RecordBook:" << '\n';
                for (auto &[Subject, sco]:RecordBook)
                {
                    out << Subject << " - " << sco << '\n';
                }
            }
        }
        out << "endgroup\n";
    }
}

void loadFromFile(const std::string& filename, Groups& outGroups)
{
    std::ifstream in(filename);
    if (in.is_open())
    {
        outGroups.clear();
        std::string currentGroup;

        while (std::getline(in, currentGroup))
        {
            if (currentGroup == "endgroup") continue;

            while (true)
            {
                Student student;

                if (!std::getline(in, student.Name)) break;
                if (student.Name == "endgroup") break;

                std::string yearStr;
                std::getline(in, yearStr);
                student.Year = std::stoi(yearStr);

                std::string sizeStr;
                std::getline(in, sizeStr);
                int subjectCount = std::stoi(sizeStr);

                for (int i = 0; i < subjectCount; i++)
                {
                    std::string subject;
                    std::getline(in, subject);

                    std::string scoreStr;
                    std::getline(in, scoreStr);
                    int scoreValue = std::stoi(scoreStr);

                    student.RecordBook[subject] = static_cast<Score>(scoreValue);
                }

                outGroups[currentGroup].push_back(student);
            }
        }
    }
}