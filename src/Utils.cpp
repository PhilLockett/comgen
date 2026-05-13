/**
 * @file    Utils.cpp
 * @author  Phil Lockett <phillockett65@gmail.com>
 * @version 1.0
 *
 * @section LICENSE
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * General Public License for more details at
 * https://www.gnu.org/copyleft/gpl.html
 *
 * @section DESCRIPTION
 *
 * Utility code Implementation.
 */

#include <cstring>
#include <algorithm>
#include <ctime>
#include <sstream>
#include <iomanip>

#include "Utils.h"


///////////////////////////////////////////////////////////////////////////////

/**
 * @brief Remove any trailing whitespace from a string.
 * 
 * @param input string to be trimmed of whitespace.
 * @return std::string 
 */
std::string stripTrailingSpaces(const std::string & input)
{
    std::string output{input};

    std::reverse_iterator it{output.rbegin()};
    for (; it != output.rend(); ++it)
    {
        if (!std::isspace(*it))
            break;

        output.resize(output.size()-1);
    }

    return output;
}

void dumpArgs(int argc, char * argv[])
{
    std::cout << "\t";
    for (int i{}; i < argc; ++i)
    {
        std::cout << argv[i] << " ";
    }
    std::cout << "\n";
}


///////////////////////////////////////////////////////////////////////////////

const std::string makeIndent(size_t offset)
{
    const std::string indent(offset, ' ');

    return indent;
}

std::string Centre(const std::string & line, size_t width)
{
    const auto len{line.length()};
    if (len >= width)
        return line;

    const size_t offset{(width - len)/2};

    return makeIndent(offset) + line;
}

/**
 * @brief Calculate the padding size required to centre a line within a column.
 * 
 * @param line to be centred.
 * @param width of the column.
 * @return size_t of the padding required.
 */
size_t calcCentre(const std::string & line, size_t width)
{
    const auto len{line.length()};
    if (len >= width)
        return 0;

    return (width - len)/2;
}

size_t calcCentre(const std::string_view & line, size_t width)
{
    const auto len{line.length()};
    if (len >= width)
        return 0;

    return (width - len)/2;
}


///////////////////////////////////////////////////////////////////////////////

size_t wordEnd(const std::string & line, size_t width)
{
    const auto end{line.find_last_not_of(WHITESPACE, width)};

    return (end != std::string::npos) ? end+1 : width;
}

size_t chopLength(const std::string & line, size_t width)
{
    const auto len{line.length()};
    if (len <= width)
        return len;

    // Special case for next char is a space.
    if (line[width] == ' ')
        return wordEnd(line, width);

    // size_t pos{line.find_last_of(WHITESPACE, width-1)};
    auto pos{line.find_last_of(WHITESPACE "-", width-1)};
    if (pos == std::string::npos) 
        return width;   // No space break found, so use hard chop.

    // // Special case for "--\"" em-dash quote sequence.
    if (line[pos] == '-')
    {
        if ((pos && line[pos-1] == '-' && line[pos+1] == '"') ||
            (line[pos+1] == '-' && line[pos+2] == '"'))
        {
            pos = line.find_last_of(WHITESPACE, pos-1);
            if (pos == std::string::npos) 
                return pos;   // No break found, so use hard chop.

            return wordEnd(line, pos);
        }
        if ((pos && line[pos-1] == '-') || (line[pos+1] == '-'))
        {
            pos = line.find_last_of(WHITESPACE, pos-1);
            if (pos == std::string::npos) 
                return pos;   // No break found, so use hard chop.

            return wordEnd(line, pos);
        }
    }

    return wordEnd(line, pos);
}


size_t wordEnd(const std::string_view & line, size_t width)
{
    const auto end{line.find_last_not_of(WHITESPACE, width)};

    return (end != std::string::npos) ? end+1 : width;
}

size_t chopLength(const std::string_view & line, size_t width)
{
    const auto len{line.length()};
    if (len <= width)
        return len;

    // Special case for next char is a space.
    if (line[width] == ' ')
        return wordEnd(line, width);

    // size_t pos{line.find_last_of(WHITESPACE, width-1)};
    auto pos{line.find_last_of(WHITESPACE "-", width-1)};
    if (pos == std::string::npos) 
        return width;   // No space break found, so use hard chop.

    // // Special case for "--\"" em-dash quote sequence.
    if (line[pos] == '-')
    {
        if ((pos && line[pos-1] == '-' && line[pos+1] == '"') ||
            (line[pos+1] == '-' && line[pos+2] == '"'))
        {
            pos = line.find_last_of(WHITESPACE, pos-1);
            if (pos == std::string::npos) 
                return pos;   // No break found, so use hard chop.

            return wordEnd(line, pos);
        }
        if ((pos && line[pos-1] == '-') || (line[pos+1] == '-'))
        {
            pos = line.find_last_of(WHITESPACE, pos-1);
            if (pos == std::string::npos) 
                return pos;   // No break found, so use hard chop.

            return wordEnd(line, pos);
        }
    }

    return wordEnd(line, pos);
}


std::string tail(const std::string & line, int offset)
{
    const auto pos{line.find_first_not_of(WHITESPACE, offset)};

    if (pos == std::string::npos)
        return "";

    return line.substr(pos);
}

void useTail(std::string & line, int offset)
{
    const auto pos{line.find_first_not_of(WHITESPACE, offset)};

    if (pos == std::string::npos)
        line = "";
    else
        line = line.substr(pos);
}

void useTail(std::string_view & line, int offset)
{
    const auto pos{line.find_first_not_of(WHITESPACE, offset)};

    if (pos == std::string::npos)
        line = line.substr(0, 0);
    else
        line = line.substr(pos);
}


///////////////////////////////////////////////////////////////////////////////

std::string Crop(const std::string & buffer, size_t width)
{
    std::string work{buffer};
    std::string output{};

    while (work.length() > width)
    {
        const std::string temp{Left(work, width)};
        auto i = temp.rfind(' ');
        if (i == std::string::npos)
            i = width;

        output += Left(work, i) + "\n";

        work = Mid(work, i+1);
    }

    output += work;

    return output;
}


///////////////////////////////////////////////////////////////////////////////

void TrimLeft(std::string & line, const std::string & target)
{
    if (line.empty())
        return;

    auto pos = line.find_first_not_of(target);

    if (pos != std::string::npos)
        line = line.substr(pos);
    else
    if (line.find_first_of(target) == 0)
        line = "";
}

void TrimRight(std::string & line, const std::string & target)
{
    if (line.empty())
        return;

    auto pos = line.find_last_not_of(target);

    if (pos != std::string::npos)
        line.resize(pos+1);
    else
    if (line.find_last_of(target) == line.length()-1)
        line = "";
}


///////////////////////////////////////////////////////////////////////////////

auto ToUpper = [](const unsigned char t) -> unsigned char
{
    if (((t > 0x60) && (t < 0x7B)) ||
        ((t != 0xF7) && (t > 0xDF) && (t < 0xFF)))
        return t - 0x20;

    return t;
};

void MakeUpper(std::string & String)
{
    std::transform(String.begin(), String.end(), String.begin(), ToUpper);
}

std::string MakeUpper(const std::string & String)
{
    std::string work{String};
    std::transform(work.begin(), work.end(), work.begin(), ToUpper);

    return work;
}

auto ToLower = [](const unsigned char t) -> unsigned char
{
    if (((t > 0x40) && (t < 0x5B)) ||
        ((t != 0xD7) && (t > 0xBF) && (t < 0xDF)))
        return t + 0x20;

    return t;
};

void MakeLower(std::string & String)
{
    std::transform(String.begin(), String.end(), String.begin(), ToLower);
}

std::string MakeLower(const std::string & String)
{
    std::string work{String};
    std::transform(work.begin(), work.end(), work.begin(), ToLower);

    return work;
}


///////////////////////////////////////////////////////////////////////////////

void Remove(std::string & line, char chOld)
{
    auto newEnd = std::remove(line.begin(), line.end(), chOld);
    line.erase(newEnd, line.end());
}


///////////////////////////////////////////////////////////////////////////////

void Replace(std::string & line, char chOld, char chNew)
{
    if (chOld == chNew)
        return;

    auto cSwap = [chOld, chNew](const unsigned char t) -> unsigned char { return (t == chOld) ? chNew : t; };
    std::transform(line.begin(), line.end(), line.begin(), cSwap);
}

void Replace(std::string & line, const char * lpszOld, const char * lpszNew)
{
    if (strcmp(lpszOld, lpszNew) == 0)
        return;

    auto Len = strlen(lpszOld);
    for (auto pos{line.find(lpszOld)}; pos != std::string::npos; pos = line.find(lpszOld, pos+1))
        line.replace(pos, Len, lpszNew);
}


///////////////////////////////////////////////////////////////////////////////

// bool ReplaceMultiChars(std::string & line, const std::string & before, int unicode)
// {
//     const size_t len{before.length()};
//     std::string after{unicodeToUtf8(unicode)};
//     std::string newline{line};

//     for (size_t pos = newline.find(before); pos != std::string::npos; pos = newline.find(before, pos))
//         newline.replace(pos, len, after);

//     line = newline;

//     return true;
// }

// bool ReplaceExtended(std::string & line)
// {
//     const size_t len{line.length()};
//     std::string newline{line};
//     size_t offset = newline.length() - len;

//     for (int i = 0; i < len; ++i)
//     {
//         int v = line[i];
//         if (v < 0x20)
//         {
//             std::string c{unicodeToUtf8(v & 0xFF)};
//             newline.replace(i+offset, 1, c);
//             offset = newline.length() - len;
//         }
//     }

//     line = newline;

//     return true;
// }

// const std::string leftSingleQuote{unicodeToUtf8(0x2018)};       // Left single quotation mark.
// const std::string rightSingleQuote{unicodeToUtf8(0x2019)};      // Right single quotation mark.
// const std::string leftDoubleQuote{unicodeToUtf8(0x201C)};       // Left double quotation mark.
// const std::string rightDoubleQuote{unicodeToUtf8(0x201D)};      // Right double quotation mark.

// bool ReplaceSingleQuote(std::string & line)
// {
//     for (size_t pos = line.find('\''); pos != std::string::npos; pos = line.find('\'', pos))
//         line.replace(pos, 1, rightSingleQuote);

//     for (size_t pos = line.find('`'); pos != std::string::npos; pos = line.find('`', pos))
//         line.replace(pos, 1, leftSingleQuote);

//     return true;
// }

// void ReplaceSingleLeftQuote(std::string & line)
// {
//     Replace(line, '`', '\'');
// }

// bool ReplaceDoubleQuote(std::string & line, bool left)
// {
//     for (size_t pos = line.find('"'); pos != std::string::npos; pos = line.find('"', pos))
//     {
//         if (left)
//         {
//             line.replace(pos, 1, leftDoubleQuote);
//             left = false;
//         }
//         else
//         {
//             line.replace(pos, 1, rightDoubleQuote);
//             left = true;
//         }
//     }

//     return left;
// }



// std::string fancyString(const std::string & Buffer)
// {
//     std::string output{Buffer};

//     ReplaceExtended(output);
//     ReplaceMultiChars(output, "...", 0x2026);   // ellipsis
//     ReplaceMultiChars(output, "?!", 0x203D);    // interrobang
//     ReplaceMultiChars(output, "!?", 0x203D);    // interrobang
//     ReplaceMultiChars(output, "--", 0x2014);    // em-dash

//     ReplaceSingleQuote(output);
//     ReplaceDoubleQuote(output);

//     return output;
// }

// bool fancyString(std::string & dest, bool left)
// {
//     ReplaceExtended(dest);
//     ReplaceMultiChars(dest, "...", 0x2026);   // ellipsis
//     ReplaceMultiChars(dest, "?!", 0x203D);    // interrobang
//     ReplaceMultiChars(dest, "!?", 0x203D);    // interrobang
//     ReplaceMultiChars(dest, "--", 0x2014);    // em-dash

//     ReplaceSingleQuote(dest);
//     return ReplaceDoubleQuote(dest, left);
// }


///////////////////////////////////////////////////////////////////////////////

/**
 * @brief Split a line (a maximum of items times), delimited by '|' into a 
 * vector of strings.
 * 
 * @param line to be split.
 * @param items maximum number of items.
 * @return std::vector<std::string> 
 */
std::vector<std::string> split(const std::string & line, size_t items)
{
    size_t start{};
    size_t end = line.find(iSep, start);
    std::vector<std::string> list{};
    while (end != std::string::npos && items > 1)
    {
        --items;
        list.emplace_back(line.substr(start, end-start));

        start = end + 1;
        end = line.find(iSep, start);
    }
    list.emplace_back(line.substr(start));

    return list;
}

/**
 * @brief Split a line, delimited by any of the tokens into a vector of strings.
 * 
 * @param line to be split.
 * @param tokens to split by.
 * @return std::vector<std::string> 
 */
std::vector<std::string> split(const std::string & line, const std::string & tokens)
{
    size_t start{};
    size_t end = line.find_first_of(tokens, start);
    std::vector<std::string> list{};
    while (end != std::string::npos)
    {
        list.emplace_back(line.substr(start, end-start));

        start = end + 1;
        end = line.find_first_of(tokens, start);
    }
    list.emplace_back(line.substr(start));

    return list;
}

std::string dateString(size_t year, size_t mon, size_t day)
{
    std::tm tm{};
    tm.tm_year = year - 1900;
    tm.tm_mon  = mon - 1;
    tm.tm_mday = day;

    std::ostringstream out;
    out << std::put_time(&tm, "%d %B %Y");
    std::string output{out.str()};
    if (output[0] == '0')
        return output.substr(1);
    return output;
}

std::string dateString(const std::string & date)
{
    std::vector<std::string> nums{split(date, "/")};

    if (nums.size() < 3)
        return "";

    size_t D = stoi(nums[0]);
    size_t M = stoi(nums[1]);
    size_t Y = stoi(nums[2]);
    Y += (Y > 85) ? 1900 : 2000;

    return dateString(Y, M, D);
}
