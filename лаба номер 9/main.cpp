#include <iostream>    
#include <fstream>    
#include <vector>     
#include <string>    
#include <cstdint>  
#include <Windows.h>

struct LineInfo {
    int32_t maxLength;      // макс длина подстроки из одинаковых букв
    int32_t lineNumber;     // номер строки в файле
    std::string text;       // текст строки

    // конструктор
    LineInfo(int32_t len, int32_t num, const std::string& txt)
        : maxLength(len), lineNumber(num), text(txt) {
    }
};

// функция для приведения символа к нижнему регистру
char toLowerRussian(char c) {
    unsigned char uc = static_cast<unsigned char>(c);

    // А-Я (кроме Ё)
    if (uc >= 192 && uc <= 223 && uc != 168) {
        return static_cast<char>(uc + 32); // в строчные
    }
    // Ё
    else if (uc == 168) {
        return static_cast<char>(184); // ё
    }

    return c;
}

// русская ли буква
bool isRussianLetter(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    char lowerC = toLowerRussian(c);
    unsigned char lowerUc = static_cast<unsigned char>(lowerC);

    // русские буквы в кодировке Windows-1251
    return (lowerUc >= 224 && lowerUc <= 255) || // а-я
        lowerUc == 184 || // ё
        uc == 168;        // Ё 
}

// находит максимальную длину подстроки из одинаковых русских букв
int32_t findMaxSameLetterSubstring(const std::string& line) {
    int32_t maxLength{ 0 };
    int32_t currentLength{ 0 };
    char currentChar = '\0';

    for (char c : line) {
        char lowerC = toLowerRussian(c);

        if (isRussianLetter(lowerC)) {
            if (lowerC == currentChar) {
                currentLength++;
            }
            else {
                currentChar = lowerC;
                currentLength = 1;
            }

            if (currentLength > maxLength) {
                maxLength = currentLength;
            }
        }
        else {
            currentChar = '\0';
            currentLength = 0;
        }
    }

    return maxLength;
}

// читает строки из файла
std::vector<std::string> readLinesFromFile(const std::string& filename) {
    std::vector<std::string> lines;

    try {
        std::ifstream file(filename);

        if (!file.is_open()) {
            throw std::runtime_error("Не удалось открыть файл! " + filename);
        }

        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            lines.push_back(line);
        }

        if (lines.empty()) {
            throw std::runtime_error("Файл пуст!");
        }

        file.close();
    }
    catch (const std::exception& e) {
        throw std::runtime_error("Ошибка при чтении файла: " + std::string(e.what()));
    }

    return lines;
}

std::vector<LineInfo> analyzeLines(const std::vector<std::string>& lines) {
    std::vector<LineInfo> lineInfo;

    try {
        if (lines.empty()) {
            throw std::runtime_error("Список строк пуст!");
        }

        int32_t lineNumber{ 1 };
        for (const auto& line : lines) {
            if (line.empty()) {
                lineNumber++;
                continue;
            }

            int32_t maxLength = findMaxSameLetterSubstring(line);
            lineInfo.emplace_back(maxLength, lineNumber, line);
            lineNumber++;
        }

        if (lineInfo.empty()) {
            throw std::runtime_error("Нет строк для анализа!");
        }
    }
    catch (const std::exception& e) {
        throw std::runtime_error("Ошибка при анализе строк: " + std::string(e.what()));
    }

    return lineInfo;
}

// находит максимальную длину среди всех строк
int32_t findGlobalMaxLength(const std::vector<LineInfo>& lineInfo) {
    if (lineInfo.empty()) {
        return 0;
    }
    int32_t globalMaxLength{ 0 };
    for (const auto& info : lineInfo) {
        if (info.maxLength > globalMaxLength) {
            globalMaxLength = info.maxLength;
        }
    }

    return globalMaxLength;
}

// Находит строки с максимальной длиной подстроки
std::vector<LineInfo> findLinesWithMaxLength(const std::vector<LineInfo>& lineInfo, int32_t globalMaxLength) {
    std::vector<LineInfo> result;

    for (const auto& info : lineInfo) {
        if (info.maxLength == globalMaxLength) {
            result.push_back(info);
        }
    }

    return result;
}

// Выводит результаты на консоль
void printResults(const std::vector<LineInfo>& maxLines, int32_t globalMaxLength) {
    std::cout << "РЕЗУЛЬТАТЫ АНАЛИЗА\n";
    std::cout << "Максимальная длина подстроки из одинаковых русских букв: " << globalMaxLength << '\n';
    std::cout << "Найдено строк с такой подстрокой: " << maxLines.size() << '\n';

    // ограничение,выводим первыми 10 строк
    size_t outputCount = (maxLines.size() > 10) ? 10 : maxLines.size();
    std::cout << "Выводим первые " << outputCount << " строк:\n";

    for (size_t i = 0; i < outputCount; ++i) {
        const auto& lineInfo = maxLines[i];

        std::cout << "\nСтрока" << (i + 1) << ":\n";
        std::cout << "Номер в файле: " << lineInfo.lineNumber << '\n';
        std::cout << "Содержимое: " << lineInfo.text << '\n';
        std::cout << "Длина максимальной подстроки: " << lineInfo.maxLength << '\n';
    }
    // если строк больше 10
    if (maxLines.size() > 10) {
        std::cout << "Пропущено " << (maxLines.size() - 10) << " строк с такой же максимальной длиной!\n";
    }
}

// сохраняет результат в файл output.txt ( чтобы попробовать сохранять результат в файл :) )
void saveResultsToFile(const std::string& filename,
    const std::vector<LineInfo>& maxLines, int32_t globalMaxLength) {
    try {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Не удалось создать файл " + filename);
        }

        file << "РЕЗУЛЬТАТЫ АНАЛИЗА СТРОК \n";
        file << "Максимальная длина подстроки из одинаковых русских букв: " << globalMaxLength << '\n';
        file << "Найдено строк с такой подстрокой: " << maxLines.size() << '\n';

        // только 10 строк 
        size_t outputCount = (maxLines.size() > 10) ? 10 : maxLines.size();
        file << "Первые " << outputCount << " строк с максимальной длиной:\n";

        for (size_t i = 0; i < outputCount; ++i) {
            const auto& lineInfo = maxLines[i];

            file << "Стока " << (i + 1) << ":\n";
            file << "Номер в файле: " << lineInfo.lineNumber << '\n';
            file << "Содержимое: " << lineInfo.text << '\n';
            file << "Максимальная длина подстроки: " << lineInfo.maxLength << '\n';
        }

        if (maxLines.size() > 10) {
            file << "Пропущено " << (maxLines.size() - 10) << " строк с такой же максимальной длиной!\n";
        }

        file.close();
        std::cout << "Результаты сохранены в файл: " << filename << '\n';

    }
    catch (const std::exception& e) {
        throw std::runtime_error("Ошибка при сохранении в файл: " + std::string(e.what()));
    }
}

int main() {
    try {
        SetConsoleCP(1251);
        SetConsoleOutputCP(1251);

        std::cout << "ПРОГРАММА ДЛЯ АНАЛИЗА СТРОК С МАКСИМАЛЬНЫМИ ПОДСТРОКАМИ\n";

        // чтение данных из файла
        std::string filename = "input.txt";
        std::cout << "Чтение файла: " << filename << '\n';
        std::vector<std::string> lines = readLinesFromFile(filename);
        std::cout << "Успешно загружено строк: " << lines.size() << '\n';
        std::vector<LineInfo> lineInfo = analyzeLines(lines);

        // Поиск максимальной длины
        int32_t globalMaxLength = findGlobalMaxLength(lineInfo);

        if (globalMaxLength == 0) {
            std::cout << "В файле не найдено последовательностей из одинаковых русских букв!\n";
            return 0;
        }

        std::cout << "Максимальная длина подстроки: " << globalMaxLength << '\n';

        // поиск строк с максимальной длиной
        std::cout << "Поиск строк с максимальной длиной подстроки!\n";
        std::vector<LineInfo> maxLines = findLinesWithMaxLength(lineInfo, globalMaxLength);
        std::cout << "Найдено строк: " << maxLines.size() << '\n';

        printResults(maxLines, globalMaxLength);

        // сохранение результатов в файл
        saveResultsToFile("output.txt", maxLines, globalMaxLength);
    }
    catch (const std::exception& e) {
        std::cerr << "ОШИБКА: " << e.what() << '\n';
    }
    return 0;
}