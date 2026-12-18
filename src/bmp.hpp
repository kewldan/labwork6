#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <vector>

struct Pixel {
    std::uint8_t blue;
    std::uint8_t green;
    std::uint8_t red;
};

class ImageBmp {
 public:
    static ImageBmp Load(const std::filesystem::path& path);
    void Save(const std::filesystem::path& path) const;

    [[nodiscard]] std::uint32_t Width() const noexcept { return width_; }
    [[nodiscard]] std::uint32_t Height() const noexcept { return height_; }
    [[nodiscard]] static std::uint16_t BitsPerPixel() noexcept { return 24; }

    Pixel& GetPixel(std::uint32_t x, std::uint32_t y) noexcept {
        return pixels_[(static_cast<std::size_t>(y) * width_) + x];
    }

    [[nodiscard]] const Pixel& GetPixel(std::uint32_t x,
                                        std::uint32_t y) const noexcept {
        return pixels_[(static_cast<std::size_t>(y) * width_) + x];
    }

 private:
    ImageBmp(std::uint32_t width, std::uint32_t height);

    std::uint32_t width_;
    std::uint32_t height_;
    std::vector<Pixel> pixels_;
};
