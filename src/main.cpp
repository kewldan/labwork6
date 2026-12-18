#include <cstdlib>
#include <cstring>
#include <exception>
#include <iostream>
#include <utility>

#include "bmp.hpp"
#include "watermark.hpp"

namespace {

void PrintUsage(std::ostream& out) {
    out << "Использование: watermark <исходник.bmp> <знак.bmp> "
           "<результат.bmp>\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && (std::strcmp(argv[1], "--help") == 0 ||
                      std::strcmp(argv[1], "-h") == 0)) {
        PrintUsage(std::cout);
        return EXIT_SUCCESS;
    }

    if (argc != 4) {
        PrintUsage(std::cerr);
        return EXIT_FAILURE;
    }

    try {
        ImageBmp original = ImageBmp::Load(argv[1]);
        const ImageBmp watermark = ImageBmp::Load(argv[2]);
        const ImageBmp result = ApplyWatermark(std::move(original), watermark);
        result.Save(argv[3]);
        std::cout << "Результат сохранён в \"" << argv[3] << "\"\n";

        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';

        return EXIT_FAILURE;
    }
}
