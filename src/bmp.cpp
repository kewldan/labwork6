#include "bmp.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <ios>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

using Header = std::array<std::uint8_t, 54>;

constexpr std::uint32_t kInfoHeaderSize = 40;
constexpr std::uint16_t kColorDepth = 24;
constexpr std::uint32_t kMaxDimension =
    std::numeric_limits<std::int32_t>::max();

static_assert(sizeof(Pixel) == 3);

std::uint32_t ReadNumber(const Header& header, std::size_t offset,
                         std::size_t size) {
    std::uint32_t value = 0;
    for (std::size_t i = 0; i < size; ++i) {
        value |= static_cast<std::uint32_t>(header[offset + i]) << (8 * i);
    }
    return value;
}

void WriteNumber(Header& header, std::size_t offset, std::size_t size,
                 std::uint32_t value) {
    for (std::size_t i = 0; i < size; ++i) {
        header[offset + i] = static_cast<std::uint8_t>(value);
        value >>= 8U;
    }
}

std::uint64_t RowSize(std::uint32_t width) {
    const std::uint64_t pixel_bytes =
        static_cast<std::uint64_t>(width) * sizeof(Pixel);
    return (pixel_bytes + 3) / 4 * 4;
}

std::runtime_error FileError(const std::filesystem::path& path,
                             const char* message) {
    return std::runtime_error(std::string(message) + " \"" + path.string() +
                              "\"");
}

}  // namespace

ImageBmp::ImageBmp(std::uint32_t width, std::uint32_t height)
    : width_(width),
      height_(height),
      pixels_(static_cast<std::size_t>(width) * height) {}

ImageBmp ImageBmp::Load(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw FileError(path, "Не удалось открыть файл");
    }

    Header header{};
    if (!input.read(reinterpret_cast<char*>(header.data()), header.size())) {
        throw FileError(path, "Не удалось прочитать заголовок BMP");
    }

    if (header[0] != 'B' || header[1] != 'M' ||
        ReadNumber(header, 14, 4) != kInfoHeaderSize ||
        ReadNumber(header, 26, 2) != 1 ||
        ReadNumber(header, 28, 2) != kColorDepth ||
        ReadNumber(header, 30, 4) != 0) {
        throw FileError(path,
                        "Ожидается несжатый 24-битный BMP с заголовком "
                        "BITMAPINFOHEADER в файле");
    }

    const std::uint32_t offset = ReadNumber(header, 10, 4);
    const std::uint32_t width = ReadNumber(header, 18, 4);
    const std::uint32_t height = ReadNumber(header, 22, 4);
    if (offset < header.size() || width == 0 || height == 0 ||
        width > kMaxDimension || height > kMaxDimension) {
        throw FileError(path,
                        "Неверные размеры или смещение пикселей в файле BMP");
    }

    const std::uint64_t bitmap_size = RowSize(width) * height;
    input.seekg(0, std::ios::end);
    const std::streamoff file_size = input.tellg();
    if (file_size < 0 ||
        static_cast<std::uint64_t>(file_size) < offset + bitmap_size ||
        bitmap_size >
            std::numeric_limits<std::uint32_t>::max() - header.size()) {
        throw FileError(path,
                        "Недопустимый размер пиксельных данных в файле BMP");
    }

    input.seekg(offset);
    ImageBmp image(width, height);
    const std::streamsize pixel_bytes =
        static_cast<std::streamsize>(width * sizeof(Pixel));
    const std::streamsize padding =
        static_cast<std::streamsize>(RowSize(width)) - pixel_bytes;
    std::array<char, 3> padding_bytes{};
    for (std::uint32_t row = height; row > 0; --row) {
        char* pixels = reinterpret_cast<char*>(&image.GetPixel(0, row - 1));
        if (!input.read(pixels, pixel_bytes) ||
            !input.read(padding_bytes.data(), padding)) {
            throw FileError(path, "Не удалось прочитать пиксели из файла BMP");
        }
    }

    return image;
}

void ImageBmp::Save(const std::filesystem::path& path) const {
    std::ofstream output(path, std::ios::binary);
    if (!output) {
        throw FileError(path, "Не удалось открыть файл для записи");
    }

    Header header{};
    const std::uint32_t bitmap_size =
        static_cast<std::uint32_t>(RowSize(width_) * height_);
    header[0] = 'B';
    header[1] = 'M';
    WriteNumber(header, 2, 4, bitmap_size + header.size());
    WriteNumber(header, 10, 4, header.size());
    WriteNumber(header, 14, 4, kInfoHeaderSize);
    WriteNumber(header, 18, 4, width_);
    WriteNumber(header, 22, 4, height_);
    WriteNumber(header, 26, 2, 1);
    WriteNumber(header, 28, 2, BitsPerPixel());
    WriteNumber(header, 34, 4, bitmap_size);
    output.write(reinterpret_cast<const char*>(header.data()), header.size());

    const std::streamsize pixel_bytes =
        static_cast<std::streamsize>(width_ * sizeof(Pixel));
    const std::streamsize padding =
        static_cast<std::streamsize>(RowSize(width_)) - pixel_bytes;
    const std::array<char, 3> zeroes{};
    for (std::uint32_t row = height_; row > 0; --row) {
        const char* pixels =
            reinterpret_cast<const char*>(&GetPixel(0, row - 1));
        output.write(pixels, pixel_bytes);
        output.write(zeroes.data(), padding);
    }

    output.close();
    if (!output) {
        throw FileError(path, "Не удалось записать файл BMP");
    }
}
