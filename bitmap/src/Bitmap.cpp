#include "Bitmap.h"
#include <fstream>
#include <stdexcept>

using namespace std;

struct HeaderBuffer // *
{
    unsigned char data[54];
};

struct PixelBuffer // *
{
    unsigned char B;
    unsigned char G;
    unsigned char R;
};

Bitmap::Bitmap(const char *path)
{
    width = 0;
    height = 0;
    pixels = nullptr;

    if (!Load(path)) // проверка создания объекта
    {
        throw runtime_error("Не удалось загрузить");
    }
}

Bitmap::~Bitmap() noexcept
{
    delete[] pixels;
}

bool Bitmap::Load(const char *path)
{
    ifstream file(path, ios::binary);

    if (!file)
    {
        return false;
    }

    HeaderBuffer *headers = new HeaderBuffer; // *

    file.read(reinterpret_cast<char *>(headers), sizeof(HeaderBuffer)); // *

    if (!file || headers->data[0] != 'B' || headers->data[1] != 'M')
    {
        delete headers; // *
        return false;
    }

    unsigned int dataOffset = *reinterpret_cast<unsigned int *>(&headers->data[10]);

    width = *reinterpret_cast<int *>(&headers->data[18]);
    height = *reinterpret_cast<int *>(&headers->data[22]);

    delete headers; // *
    headers = nullptr;

    if (!file || width <= 0 || height <= 0)
    {
        width = 0;
        height = 0;
        return false;
    }

    file.seekg(dataOffset, ios::beg); // проверка перехода к пикселям

    if (!file)
    {
        width = 0;
        height = 0;
        return false;
    }

    pixels = new Pixel[width * height];
    PixelBuffer *buffer = new PixelBuffer; // *

    int padding = (4 - (width * 3) % 4) % 4;

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int index = y * width + x;

            file.read(
                reinterpret_cast<char *>(buffer), // *
                sizeof(PixelBuffer));

            if (!file)
            {
                delete buffer; // *
                delete[] pixels;
                pixels = nullptr;
                width = 0;
                height = 0;

                return false;
            }

            pixels[index].B = buffer->B;
            pixels[index].G = buffer->G;
            pixels[index].R = buffer->R;

            pixels[index].Y = 0.2126 * pixels[index].R + 0.7152 * pixels[index].G + 0.0722 * pixels[index].B;
        }

        file.seekg(padding, ios::cur);

        if (!file)
        {
            delete buffer; // *
            delete[] pixels;
            pixels = nullptr;
            width = 0;
            height = 0;

            return false;
        }
    }

    delete buffer; // *

    return true;
}

Pixel Bitmap::GetPixel(int x, int y) const
{
    if (x < 0 || x >= width || y < 0 || y >= height) // проверка координат
    {
        throw out_of_range("Координаты пикселя выходят за границы");
    }

    int index = y * width + x;

    return pixels[index];
}
