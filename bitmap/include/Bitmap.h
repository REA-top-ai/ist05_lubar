#ifndef BITMAP_H
#define BITMAP_H

#include "Pixel.h"

class Bitmap
{
private:
    Pixel *pixels;
    bool Load(const char *path);

public:
    Bitmap(const char *path);
    ~Bitmap() noexcept; // не выбрасывать исключения
    // запрет создания копии bitmap
    Bitmap(const Bitmap &) = delete;
    // запрет присваивания одного bitmap другому
    Bitmap &operator=(const Bitmap &) = delete;

    Pixel GetPixel(int x, int y) const;
    int width;
    int height;
};

#endif
