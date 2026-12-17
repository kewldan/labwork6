#include "bmp.hpp"
#include "watermark.hpp"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <ios>
#include <stdexcept>
#include <string>

namespace {

constexpr std::array<unsigned char, 70> kSampleBmp{
    'B', 'M', 70, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0,
    40, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 1, 0, 24, 0,
    0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    15, 25, 35, 45, 55, 65, 0, 0,
    5, 10, 20, 70, 80, 90, 0, 0,
};

void ExpectPixel(Pixel actual, Pixel expected) {
    EXPECT_EQ(actual.blue, expected.blue);
    EXPECT_EQ(actual.green, expected.green);
    EXPECT_EQ(actual.red, expected.red);
}

class BmpTest : public testing::Test {
protected:
    void SetUp() override {
        const auto* test = testing::UnitTest::GetInstance()->current_test_info();
        path_ = std::string(test->name()) + ".bmp";
    }

    void WriteInput(const std::array<unsigned char, 70>& bytes = kSampleBmp,
                     std::size_t length = kSampleBmp.size()) {
        std::ofstream file(path_, std::ios::binary);
        file.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(length));
        file.close();
        ASSERT_TRUE(file);
    }

    std::filesystem::path path_;
};

TEST_F(BmpTest, ReadsPixelsInTopDownOrder) {
    WriteInput();
    const auto image = ImageBmp::Load(path_);

    ASSERT_EQ(image.Width(), 2U);
    ASSERT_EQ(image.Height(), 2U);
    EXPECT_EQ(ImageBmp::BitsPerPixel(), 24U);
    ExpectPixel(image.GetPixel(0, 0), {5, 10, 20});
    ExpectPixel(image.GetPixel(1, 0), {70, 80, 90});
    ExpectPixel(image.GetPixel(0, 1), {15, 25, 35});
    ExpectPixel(image.GetPixel(1, 1), {45, 55, 65});
}

TEST_F(BmpTest, SavesModifiedPixels) {
    WriteInput();
    auto image = ImageBmp::Load(path_);
    image.GetPixel(0, 1) = {230, 160, 100};
    image.Save(path_);

    const auto saved = ImageBmp::Load(path_);
    ASSERT_EQ(saved.Width(), 2U);
    ASSERT_EQ(saved.Height(), 2U);
    ExpectPixel(saved.GetPixel(0, 0), {5, 10, 20});
    ExpectPixel(saved.GetPixel(0, 1), {230, 160, 100});
}

TEST_F(BmpTest, RejectsInvalidSignature) {
    auto bytes = kSampleBmp;
    bytes[0] = 'X';
    WriteInput(bytes);

    EXPECT_THROW(ImageBmp::Load(path_), std::runtime_error);
}

TEST_F(BmpTest, RejectsTruncatedPixels) {
    WriteInput(kSampleBmp, kSampleBmp.size() - 3);

    EXPECT_THROW(ImageBmp::Load(path_), std::runtime_error);
}

TEST_F(BmpTest, MixesChannelsWithoutOverflow) {
    WriteInput();
    const auto original = ImageBmp::Load(path_);
    auto mark = original;
    mark.GetPixel(0, 0) = {255, 253, 250};
    mark.GetPixel(1, 0) = {200, 0, 9};

    const auto result = ApplyWatermark(original, mark);

    ExpectPixel(result.GetPixel(0, 0), {130, 131, 135});
    ExpectPixel(result.GetPixel(1, 0), {135, 40, 49});
    ExpectPixel(result.GetPixel(0, 1), {15, 25, 35});
}

TEST_F(BmpTest, RejectsDifferentDimensions) {
    WriteInput();
    const auto original = ImageBmp::Load(path_);

    auto smaller = kSampleBmp;
    smaller[2] = 62;
    smaller[22] = 1;
    smaller[34] = 8;
    WriteInput(smaller, 62);
    const auto mark = ImageBmp::Load(path_);

    EXPECT_THROW(ApplyWatermark(original, mark), std::invalid_argument);
}

}  // namespace
