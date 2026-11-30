#include "bmp.h"
#include "watermark.h"

#include <iostream>
#include <utility>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Использование: " << argv[0]
                  << " <original.bmp> <mark.bmp> <result.bmp>\n";
        return 1;
    }

    BmpImage base;
    if (!base.load(argv[1])) {
        std::cerr << "Ошибка загрузки исходного изображения: " << base.lastError() << '\n';
        return 1;
    }

    BmpImage mark;
    if (!mark.load(argv[2])) {
        std::cerr << "Ошибка загрузки водяного знака: " << mark.lastError() << '\n';
        return 1;
    }

    const BmpImage result = applyWatermark(std::move(base), mark);
    if (!result.save(argv[3])) {
        std::cerr << "Ошибка сохранения результата: " << result.lastError() << '\n';
        return 1;
    }

    std::cout << "Результат сохранён в " << argv[3] << '\n';
    return 0;
}
