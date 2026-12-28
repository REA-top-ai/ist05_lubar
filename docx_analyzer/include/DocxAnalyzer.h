#ifndef DOCX_ANALYZER_H
#define DOCX_ANALYZER_H

#include <string>

using namespace std;

class DocxAnalyzer
{
private:
    int paragraphCount = 0; // абзацы
    int tableCount = 0;     // таблицы
    int imageCount = 0;     // фото
    string author;          // храним автора
    string title;           // храним название

    int countOccurrences(const string &xml, const string &tag);   // считает тег в XML("</w:p>")
    string docxPath;                                              // путь к DOCX
    bool checkZipSignature();                                     // проверка на zip
    string readFileFromDocx(const string &filePath);              // извлекает указанный файл из DOCX
    string readXmlFromDocx();                                     // извлекает основной XML
    string extractText(const string &xml);                        // получает XML и возвращает обычный текст
    string extractTagValue(const string &xml, const string &tag); // извлекает значение одного тега
    int countImagesInDocx();                                      // считает фото внутри файлов

public:
    DocxAnalyzer(const char *path); // конструктор
    string getText();               // основная фунция которая получает текст
    int getParagraphCount();        // геттеры
    int getTableCount();            // получают закрытые поля
    int getImageCount();
    string getAuthor();
    string getTitle();
};

#endif
