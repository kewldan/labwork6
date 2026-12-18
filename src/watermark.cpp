#include "watermark.hpp"

#include <cstdint>
#include <stdexcept>

#include "bmp.hpp"

namespace {

constexpr uint8_t kBlend = 50;  // 0-100

std::uint8_t Average(std::uint8_t base, std::uint8_t mark) {
    const std::uint32_t sum = (base * kBlend) + (mark * (100 - kBlend));
    return static_cast<std::uint8_t>(sum / 100);
}

}  // namespace

ImageBmp ApplyWatermark(ImageBmp original, const ImageBmp& watermark) {
    if (original.Width() != watermark.Width() ||
        original.Height() != watermark.Height()) {
        throw std::invalid_argument(
            "Размеры исходного изображения и водяного знака не совпадают");
    }

    for (std::uint32_t y = 0; y < original.Height(); ++y) {
        for (std::uint32_t x = 0; x < original.Width(); ++x) {
            Pixel& base = original.GetPixel(x, y);
            const Pixel& mark = watermark.GetPixel(x, y);
            base = {
                Average(base.blue, mark.blue),
                Average(base.green, mark.green),
                Average(base.red, mark.red),
            };
        }
    }

    return original;
}
