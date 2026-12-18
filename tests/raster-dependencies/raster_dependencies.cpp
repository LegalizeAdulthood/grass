#include <algorithm>
#include <array>

#include <gtest/gtest.h>

#include <g3d/G3d_intern.h>

namespace {

class RasterXdr : public testing::Test {
protected:
    void SetUp() override
    {
        xdr = buffer.data();
        xdrLength = static_cast<int>(buffer.size());
    }

    void TearDown() override
    {
        xdr = nullptr;
        xdrLength = 0;
    }

    std::array<char, 8> buffer{};
};

TEST_F(RasterXdr, DecodesPortableSinglePrecisionTile)
{
    const std::array<unsigned char, 4> bytes{0xC1, 0x48, 0x00, 0x00};
    std::copy(bytes.begin(), bytes.end(), reinterpret_cast<unsigned char *>(buffer.data()));
    G3D_Map map{};
    map.type = G3D_FLOAT;
    map.useXdr = G3D_USE_XDR;
    float cell = 0.0f;

    ASSERT_EQ(1, G3d_initCopyFromXdr(&map, G3D_FLOAT));
    ASSERT_EQ(1, G3d_copyFromXdr(1, reinterpret_cast<char *>(&cell)));

    EXPECT_FLOAT_EQ(-12.5f, cell);
}

TEST_F(RasterXdr, DecodesPortableDoublePrecisionTile)
{
    const std::array<unsigned char, 8> bytes{0x40, 0x09, 0x00, 0x00,
                                             0x00, 0x00, 0x00, 0x00};
    std::copy(bytes.begin(), bytes.end(), reinterpret_cast<unsigned char *>(buffer.data()));
    G3D_Map map{};
    map.type = G3D_DOUBLE;
    map.useXdr = G3D_USE_XDR;
    double cell = 0.0;

    ASSERT_EQ(1, G3d_initCopyFromXdr(&map, G3D_DOUBLE));
    ASSERT_EQ(1, G3d_copyFromXdr(1, reinterpret_cast<char *>(&cell)));

    EXPECT_DOUBLE_EQ(3.125, cell);
}

TEST(RasterCompression, RestoresCompressedBytes)
{
    std::array<unsigned char, 128> source{};
    for (std::size_t index = 0; index < source.size(); ++index)
        source[index] = static_cast<unsigned char>((index / 8) % 2);
    std::array<unsigned char, source.size()> compressed{};
    std::array<unsigned char, source.size()> restored{};

    const int size = static_cast<int>(source.size());
    const int written = G_zlib_compress(source.data(), size, compressed.data(), size);
    ASSERT_GT(written, 0);
    const int read = G_zlib_expand(compressed.data(), written, restored.data(), size);

    ASSERT_EQ(size, read);
    EXPECT_EQ(source, restored);
}

} // namespace
