/**
 * @file    Utils.h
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
 * Interface for the utility code.
 */

#if !defined(_UTILS_H__20210818_1618__INCLUDED_)
#define _UTILS_H__20210818_1618__INCLUDED_

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// #include "utf_8.h"

#define WHITESPACE " \t"
const char iSep{'|'};   // Input field seperator.


///////////////////////////////////////////////////////////////////////////////

extern std::string stripTrailingSpaces(const std::string & input);

extern void dumpArgs(int argc, char * argv[]);


///////////////////////////////////////////////////////////////////////////////

extern const std::string makeIndent(size_t offset);
extern std::string Centre(const std::string & buffer, size_t width);
extern size_t calcCentre(const std::string & line, size_t width);
extern size_t calcCentre(const std::string_view & line, size_t width);

extern size_t chopLength(const std::string & line, size_t width);
extern size_t chopLength(const std::string_view & line, size_t width);

extern std::string tail(const std::string & line, int offset);
extern void useTail(std::string & line, int offset);
extern void useTail(std::string_view & line, int offset);

extern std::string Crop(const std::string & buffer, size_t width);


///////////////////////////////////////////////////////////////////////////////

inline std::string Mid(std::string String, int nFirst)
{
    return String.substr(nFirst);
}

inline std::string Mid(std::string String, int nFirst, int nCount)
{
    return String.substr(nFirst, nCount);
}

inline std::string Left(std::string String, int nCount)
{
    String.resize(nCount);

    return String;
}

inline std::string Right(std::string String, int nCount)
{
    return String.substr(String.size()-nCount);
}

extern void TrimLeft(std::string & line, const std::string & target = WHITESPACE);
extern void TrimRight(std::string & line, const std::string & target = WHITESPACE);


///////////////////////////////////////////////////////////////////////////////

extern void MakeUpper(std::string & String);
extern std::string MakeUpper(const std::string & String);
extern void MakeLower(std::string & String);
extern std::string MakeLower(const std::string & String);

extern void Remove(std::string & line, char chOld);
extern void Replace(std::string & line, char chOld, char chNew);
extern void Replace(std::string & line, const char * lpszOld, const char * lpszNew);


///////////////////////////////////////////////////////////////////////////////

extern bool ReplaceExtended(std::string & line);
extern void ReplaceSingleLeftQuote(std::string & line);
extern bool ReplaceDoubleQuote(std::string & line, bool left = true);
extern std::string fancyString(const std::string & Buffer);
extern bool fancyString(std::string & dest, bool left);


///////////////////////////////////////////////////////////////////////////////

extern std::vector<std::string> split(const std::string & line, size_t items);
extern std::vector<std::string> split(const std::string & line, const std::string & tokens = WHITESPACE);

extern std::string dateString(size_t year, size_t mon, size_t day);
extern std::string dateString(const std::string & date);

#endif // !defined(_UTILS_H__20210818_1618__INCLUDED_)
