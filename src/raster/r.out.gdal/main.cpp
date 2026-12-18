/* GDAL raster export. Based on the command interface of the original
 * r.out.gdal script by Markus Neteler and the GRASS Development Team.
 */

#include <cstdio>
#include <cstdlib>
#include <limits>
#include <memory>
#include <string>

#include <cpl_string.h>
#include <gdal.h>
#include <ogr_srs_api.h>

#include "gis.h"
#include "gprojects.h"

namespace
{
bool supports_export(GDALDriverH driver)
{
    char **metadata = GDALGetMetadata(driver, nullptr);
    return CSLFetchBoolean(metadata, GDAL_DCAP_RASTER, false) &&
        (CSLFetchBoolean(metadata, GDAL_DCAP_CREATE, false) ||
         CSLFetchBoolean(metadata, GDAL_DCAP_CREATECOPY, false));
}

Option *define_option(const char *key, const char *description)
{
    Option *option = G_define_option();
    option->key = key;
    option->type = TYPE_STRING;
    option->description = description;
    return option;
}

bool set_projection(GDALDatasetH dataset, int projection)
{
    if (projection == PROJECTION_XY)
        return true;

    Key_Value *parameters = G_get_projinfo();
    Key_Value *units = G_get_projunits();
    pj_info info{};
    const bool initialized = parameters && units && pj_get_kv(&info, parameters, units) >= 0;
    if (parameters)
        G_free_key_value(parameters);
    if (units)
        G_free_key_value(units);
    if (!initialized)
        return false;

    char *definition = pj_get_def(info.pj, 0);
    pj_free(info.pj);
    OGRSpatialReferenceH reference = OSRNewSpatialReference(nullptr);
    const bool attached = definition &&
        OSRImportFromProj4(reference, definition) == OGRERR_NONE &&
        GDALSetSpatialRef(dataset, reference) == CE_None;
    pj_dalloc(definition);
    OSRDestroySpatialReference(reference);
    return attached;
}

bool write_raster(GDALDatasetH dataset, const Cell_head &header, int file,
                  RASTER_MAP_TYPE grass_type, GDALDataType gdal_type,
                  const Option &metadata)
{
    double transform[] = {header.west, header.ew_res, 0, header.north, 0, -header.ns_res};
    if (GDALSetGeoTransform(dataset, transform) != CE_None ||
        !set_projection(dataset, header.proj))
        return false;

    for (char **entry = metadata.answers; entry && *entry; ++entry) {
        const std::string pair(*entry);
        const std::size_t equals = pair.find('=');
        if (equals == std::string::npos || equals == 0 ||
            GDALSetMetadataItem(dataset, pair.substr(0, equals).c_str(),
                                pair.c_str() + equals + 1, nullptr) != CE_None)
            return false;
    }

    GDALRasterBandH band = GDALGetRasterBand(dataset, 1);
    const double nodata = grass_type == CELL_TYPE
        ? static_cast<double>(std::numeric_limits<CELL>::min())
        : std::numeric_limits<double>::quiet_NaN();
    if (GDALSetRasterNoDataValue(band, nodata) != CE_None)
        return false;

    std::unique_ptr<void, decltype(&G_free)> row(G_allocate_raster_buf(grass_type), G_free);
    for (int y = 0; y < header.rows; ++y) {
        if (G_get_raster_row_nomask(file, row.get(), y, grass_type) < 0 ||
            GDALRasterIO(band, GF_Write, 0, y, header.cols, 1,
                         row.get(), header.cols, 1, gdal_type, 0, 0) != CE_None)
            return false;
    }
    return true;
}
} // namespace

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Export a raster map using GDAL.";
    Flag *list = G_define_flag();
    list->key = 'l';
    list->description = "List available output formats";
    Option *input = define_option("input", "Name of input raster map");
    input->gisprompt = "old,cell,raster";
    Option *format = define_option("format", "GDAL output format");
    Option *output = define_option("output", "Name of output file");
    Option *creation = define_option("createopt", "Driver creation options as KEY=VALUE");
    creation->multiple = YES;
    Option *metadata = define_option("metaopt", "Dataset metadata as KEY=VALUE");
    metadata->multiple = YES;
    if (G_parser(argc, argv) != 0)
        return EXIT_FAILURE;
    GDALAllRegister();

    if (list->answer) {
        for (int index = 0; index < GDALGetDriverCount(); ++index) {
            GDALDriverH driver = GDALGetDriver(index);
            if (supports_export(driver))
                std::printf("%s: %s\n", GDALGetDriverShortName(driver),
                            GDALGetDriverLongName(driver));
        }
        return EXIT_SUCCESS;
    }

    if (!input->answer || !format->answer || !output->answer)
        G_fatal_error("Specify input, format and output, or use -l to list formats");
    GDALDriverH driver = GDALGetDriverByName(format->answer);
    if (!driver || !supports_export(driver))
        G_fatal_error("GDAL cannot write raster format <%s>", format->answer);

    char *mapset = G_find_cell2(input->answer, "");
    if (!mapset)
        G_fatal_error("Raster map <%s> not found", input->answer);
    Cell_head header{};
    if (G_get_cellhd(input->answer, mapset, &header) < 0)
        G_fatal_error("Cannot read the header of raster map <%s>", input->answer);
    G_set_window(&header);
    const RASTER_MAP_TYPE grass_type = G_raster_map_type(input->answer, mapset);
    const GDALDataType gdal_type = grass_type == CELL_TYPE ? GDT_Int32
        : grass_type == FCELL_TYPE ? GDT_Float32 : GDT_Float64;
    const int file = G_open_cell_old(input->answer, mapset);
    if (file < 0)
        G_fatal_error("Cannot open raster map <%s>", input->answer);

    const bool can_create = CSLFetchBoolean(GDALGetMetadata(driver, nullptr),
                                            GDAL_DCAP_CREATE, false);
    std::unique_ptr<char, decltype(&G_free)> temporary(can_create ? nullptr : G_tempfile(), G_free);
    GDALDriverH writer = can_create ? driver : GDALGetDriverByName("GTiff");
    GDALDatasetH dataset = GDALCreate(writer, can_create ? output->answer : temporary.get(),
                                      header.cols, header.rows, 1, gdal_type,
                                      can_create ? creation->answers : nullptr);
    bool success = dataset && write_raster(dataset, header, file, grass_type, gdal_type, *metadata);
    G_close_cell(file);
    if (success && temporary) {
        GDALDatasetH copy = GDALCreateCopy(driver, output->answer, dataset, false,
                                           creation->answers, nullptr, nullptr);
        success = copy && GDALClose(copy) == CE_None;
    }
    if (dataset)
        success = (GDALClose(dataset) == CE_None) && success;
    if (temporary)
        std::remove(temporary.get());
    if (!success)
        G_fatal_error("Cannot export raster <%s> to <%s>", input->answer, output->answer);
    return EXIT_SUCCESS;
}
