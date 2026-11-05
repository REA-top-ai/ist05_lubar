#include <iostream>
#include <exception>
#include "Bitmap.h"

using namespace std;

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        cout << "Укажите путь к BMP-файлу\n";
        return 1;
    }
    try
    {
        const char *path = argv[1];

        Bitmap image(path);

        cout << "Ширина: " << image.width << "\n";
        cout << "Высота: " << image.height << "\n";

        Pixel leftBottom = image.GetPixel(0, 0);
        Pixel rightBottom = image.GetPixel(image.width - 1, 0);
        Pixel leftTop = image.GetPixel(0, image.height - 1);
        Pixel rightTop = image.GetPixel(image.width - 1, image.height - 1);

        cout << "Левый нижний: R: " << static_cast<int>(leftBottom.R) << " G: " << static_cast<int>(leftBottom.G) << " B: " << static_cast<int>(leftBottom.B) << " Y: " << leftBottom.Y << "\n";
        cout << "Правый нижний: R: " << static_cast<int>(rightBottom.R) << " G: " << static_cast<int>(rightBottom.G) << " B: " << static_cast<int>(rightBottom.B) << " Y: " << rightBottom.Y << "\n";
        cout << "Левый верхний: R: " << static_cast<int>(leftTop.R) << " G: " << static_cast<int>(leftTop.G) << " B: " << static_cast<int>(leftTop.B) << " Y: " << leftTop.Y << "\n";
        cout << "Правый верхний: R: " << static_cast<int>(rightTop.R) << " G: " << static_cast<int>(rightTop.G) << " B: " << static_cast<int>(rightTop.B) << " Y: " << rightTop.Y << "\n";
    }
    catch (const exception &error)
    {
        cout << "Ошибка: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
