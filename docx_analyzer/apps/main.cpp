#include <iostream>
#include <exception>
#include "DocxAnalyzer.h"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cout << "Укажите путь к DOCX-файлу\n";
        return 1;
    }

    try
    {
        DocxAnalyzer analyzer(argv[1]); //создаем анализатор
        string text = analyzer.getText(); //запуск анализа

        cout << "Название: " << analyzer.getTitle() << "\n";
        cout << "Автор: " << analyzer.getAuthor() << "\n";
        cout << "Количество абзацев: " << analyzer.getParagraphCount() << "\n";
        cout << "Количество таблиц: " << analyzer.getTableCount() << "\n";
        cout << "Количество изображений: " << analyzer.getImageCount() << "\n";
        cout << "\nТекст документа:\n";
        cout << text;
    }
    catch (const exception &error)
    {
        cout << "Ошибка: " << error.what() << "\n";
        return 1;
    }

    return 0;
}
