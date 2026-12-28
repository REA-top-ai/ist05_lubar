#include "DocxAnalyzer.h"
#include <fstream>
#include <cstdio>
#include <stdexcept>

DocxAnalyzer::DocxAnalyzer(const char *path)
{
    if (path == nullptr || path[0] == '\0')
    {
        throw invalid_argument("Путь к DOCX-файлу не указан");
    }

    docxPath = path;

    if (!checkZipSignature())
    {
        throw runtime_error("Не удалось открыть DOCX-файл или файл имеет неверный формат");
    }
}

bool DocxAnalyzer::checkZipSignature()
{
    ifstream file(docxPath, ios::binary);

    if (!file)
    {
        return false;
    }

    char signature[2];

    file.read(signature, 2);

    if (file.gcount() != 2)
    {
        return false;
    }

    return signature[0] == 'P' && signature[1] == 'K';
}

string DocxAnalyzer::readFileFromDocx(const string &filePath)
{
    string command = "unzip -p \"" + docxPath + "\" \"" + filePath + "\"";

    FILE *pipe = popen(command.c_str(), "r");

    if (pipe == nullptr)
    {
        return "";
    }

    string result;
    char buffer[4096];

    while (fgets(buffer, sizeof(buffer), pipe) != nullptr)
    {
        result += buffer;
    }

    int commandResult = pclose(pipe);

    if (commandResult != 0)
    {
        return "";
    }

    return result;
}

string DocxAnalyzer::readXmlFromDocx()
{
    return readFileFromDocx("word/document.xml");
}

string DocxAnalyzer::extractText(const string &xml)
{
    string text;
    size_t paragraphPosition = 0;

    while (true)
    {
        size_t paragraphStart = xml.find("<w:p", paragraphPosition);

        if (paragraphStart == string::npos)
        {
            break;
        }

        size_t paragraphEnd = xml.find("</w:p>", paragraphStart);

        if (paragraphEnd == string::npos)
        {
            break;
        }

        size_t textPosition = paragraphStart;

        while (true)
        {
            size_t openTag = xml.find("<w:t", textPosition);

            if (openTag == string::npos || openTag > paragraphEnd)
            {
                break;
            }

            size_t textStart = xml.find('>', openTag);

            if (textStart == string::npos || textStart > paragraphEnd)
            {
                break;
            }

            textStart++;

            size_t closeTag = xml.find("</w:t>", textStart);

            if (closeTag == string::npos || closeTag > paragraphEnd)
            {
                break;
            }

            text += xml.substr(textStart, closeTag - textStart);
            textPosition = closeTag + 6;
        }

        text += "\n";
        paragraphPosition = paragraphEnd + 6;
    }

    return text;
}

int DocxAnalyzer::countOccurrences(const string &xml, const string &tag)
{
    int count = 0;
    size_t position = 0;

    while (true)
    {
        position = xml.find(tag, position);

        if (position == string::npos)
        {
            break;
        }

        count++;
        position += tag.length();
    }

    return count;
}

string DocxAnalyzer::extractTagValue(const string &xml, const string &tag)
{
    string openTag = "<" + tag;
    string closeTag = "</" + tag + ">";

    size_t openTagPosition = xml.find(openTag);

    if (openTagPosition == string::npos)
    {
        return "";
    }

    size_t valueStart = xml.find('>', openTagPosition);

    if (valueStart == string::npos)
    {
        return "";
    }

    valueStart++;

    size_t valueEnd = xml.find(closeTag, valueStart);

    if (valueEnd == string::npos)
    {
        return "";
    }

    return xml.substr(valueStart, valueEnd - valueStart);
}

int DocxAnalyzer::countImagesInDocx()
{
    string command =
        "unzip -Z1 \"" + docxPath + "\" \"word/media/*\" 2>/dev/null";

    FILE *pipe = popen(command.c_str(), "r");

    if (pipe == nullptr)
    {
        return 0;
    }

    int count = 0;
    char buffer[4096];

    while (fgets(buffer, sizeof(buffer), pipe) != nullptr)
    {
        string fileName = buffer;

        if (!fileName.empty() && fileName.back() != '/')
        {
            count++;
        }
    }

    pclose(pipe);

    return count;
}

string DocxAnalyzer::getText()
{
    string xml = readXmlFromDocx();

    if (xml.empty())
    {
        throw runtime_error("Не удалось прочитать word/document.xml");
    }

    paragraphCount = countOccurrences(xml, "</w:p>");
    tableCount = countOccurrences(xml, "</w:tbl>");
    imageCount = countImagesInDocx();

    string coreXml = readFileFromDocx("docProps/core.xml");

    author = extractTagValue(coreXml, "dc:creator");
    title = extractTagValue(coreXml, "dc:title");

    return extractText(xml);
}

int DocxAnalyzer::getParagraphCount()
{
    return paragraphCount;
}

int DocxAnalyzer::getTableCount()
{
    return tableCount;
}

int DocxAnalyzer::getImageCount()
{
    return imageCount;
}

string DocxAnalyzer::getAuthor()
{
    return author;
}

string DocxAnalyzer::getTitle()
{
    return title;
}
