#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

#include <gtest/gtest.h>
#include "gis.h"
#include <gis/implementation.h>

namespace
{
class GisLocation : public testing::Test
{
protected:
    void SetUp() override
    {
        const std::string stamp =
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        root = std::filesystem::temp_directory_path() / ("grass location " + stamp);
        ASSERT_TRUE(std::filesystem::create_directory(root));

        const std::string gisrc = (root / "session").string();
        std::ofstream session(gisrc);
        session << "GISDBASE: " << root.string() << '\n';
        session.close();
        ASSERT_TRUE(session.good());
        G_set_gisrc_file(gisrc.c_str());
        G_read_env();
        G_set_program_name("test-location");
        G_no_gisinit();
    }

    void TearDown() override
    {
        std::error_code error;
        std::filesystem::remove_all(root, error);
        EXPECT_FALSE(error);
    }

    std::filesystem::path root;
};

TEST_F(GisLocation, CreatesReadableRegionInDatabasePathWithSpaces)
{
    char name[] = "sample";
    Cell_head window{};
    window.proj = PROJECTION_XY;
    window.north = 2;
    window.east = 3;
    window.rows = 2;
    window.cols = 3;
    window.ns_res = 1;
    window.ew_res = 1;
    Cell_head saved{};

    ASSERT_EQ(G_make_location(name, &window, nullptr, nullptr, nullptr), 0);

    ASSERT_EQ(G_get_default_window(&saved), 1);
    EXPECT_EQ(saved.rows, window.rows);
    EXPECT_EQ(saved.cols, window.cols);
    EXPECT_DOUBLE_EQ(saved.east, window.east);
}
}
