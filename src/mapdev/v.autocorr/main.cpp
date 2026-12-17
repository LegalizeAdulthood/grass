/*-v.autocorr
**
** Author: James Darrell McCauley (mccauley@ecn.purdue.edu)
**         USDA Fellow
**         Department of Agricultural Engineering
**         Purdue University
**         West Lafayette, Indiana 47907-1146 USA
**
** Permission to use, copy, modify, and distribute this software and its
** documentation for any purpose and without fee is hereby granted. This
** software is provided "as is" without express or implied warranty.
**
** Reference: Griffith, Daniel A.  1987. Spatial Autcorrelation---A Primer.
** 1710 Sixteenth St NW, Washington, DC: Assoc of Am Geographers.
**
** Modification History:
** 15 Apr 92 - Created by James Darrell McCauley <mccauley@ecn.purdue.edu>
** 20 May 92 - Added capability to calculate means and std errs
**                                               <mccauley@ecn.purdue.edu>
** 27 May 92 - Added chatter and -h flag <mccauley@ecn.purdue.edu>
**/

#include "polygon_adjacency.h"
#include "spatial_hypothesis.h"
#include "spatial_statistics.h"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
Flag *flag(char key, const char *description)
{
    Flag *setting = G_define_flag();
    setting->key = key;
    setting->description = description;
    return setting;
}

void print_matrix(std::ostream &output, const PolygonNeighbors &neighbors, bool weights)
{
    output << (weights ? "Weight Matrix\n" : "Connectivity Matrix\n");
    for (const std::vector<std::size_t> &row : neighbors)
    {
        // Use unit row sums for weights while keeping binary connectivity.
        const double positive = weights && !row.empty() ? 1.0 / row.size() : 1.0;
        std::vector<std::size_t>::const_iterator neighbor = row.begin();
        for (std::size_t column = 0; column < neighbors.size(); ++column)
        {
            if (column)
                output << ' ';
            const bool connected = neighbor != row.end() && *neighbor == column;
            output << (connected ? positive : 0);
            if (connected)
                ++neighbor;
        }
        output << '\n';
    }
}

void print_z(std::ostream &output, double value)
{
    if (std::isfinite(value))
        output << value;
    else
        output << "undefined";
}

void print_distributions(std::ostream &output, const SpatialHypothesis &hypothesis)
{
    output << "Sampling Distributions under different assumptions\n";
    const auto distribution = [&](const char *name, const SpatialDistribution &data) {
        output << '\t' << name << ": Mean(GR)=" << data.mean.geary
               << "\tMean(MC)=" << data.mean.moran
               << "\n\t               Var(GR)=" << data.variance.geary
               << "\tVar(MC)=" << data.variance.moran << '\n';
    };
    distribution("Randomization", hypothesis.randomization);
    distribution("Normalization", hypothesis.normalization);
    output << "\nSignificance Tests\n"
              "\tHo: Mean(MC) = -1/(n-1)\tHo: Mean(GR) = 1\n";
    const auto scores = [&](const char *name, const SpatialDistribution &data) {
        output << '\t' << name << ": Z(MC)=";
        print_z(output, data.z.moran);
        output << "\tZ(GR)=";
        print_z(output, data.z.geary);
        output << '\n';
    };
    scores("Randomization", hypothesis.randomization);
    scores("Normalization", hypothesis.normalization);
}

PolygonAdjacency observations(char *name, char *mapset)
{
    Map_info map{};
    const int level = Vect_open_old(&map, name, mapset);
    if (level != 2)
    {
        if (level > 0)
            Vect_close(&map);
        throw std::runtime_error("Build vector topology with v.support before calculating autocorrelation");
    }
    std::unique_ptr<Map_info, decltype(&Vect_close)> opened(&map, Vect_close);

    Categories categories{};
    if (G_read_vector_cats(name, mapset, &categories) < 0)
        throw std::runtime_error("Unable to read numeric vector category labels");
    const std::unique_ptr<Categories, decltype(&G_free_cats)> labels(&categories, G_free_cats);

    PolygonAdjacency result = read_polygon_adjacency(map, categories);
    if (result.values.empty())
        throw std::runtime_error("No labeled vector areas to analyze");
    if (Vect_close(opened.release()) != 0)
        throw std::runtime_error("Unable to close the input vector");
    return result;
}
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Calculate spatial autocorrelation for labeled vector areas.";

    Option *input = G_define_option();
    input->key = "vect";
    input->type = TYPE_STRING;
    input->required = YES;
    input->gisprompt = "old,dig,vector";
    input->description = "Vector map with numeric area labels";

    Option *mapset_option = G_define_option();
    mapset_option->key = "mapset";
    mapset_option->type = TYPE_STRING;
    mapset_option->description = "Vector mapset (defaults to current mapset)";

    Option *file_option = G_define_option();
    file_option->key = "output";
    file_option->type = TYPE_STRING;
    file_option->description = "Output report file";

    const Flag *weights = flag('w', "Print the row-standardized weight matrix");
    const Flag *connectivity = flag('c', "Print the connectivity matrix");
    const Flag *matrix_only = flag('n', "Suppress autocorrelation statistics");
    const Flag *hypothesis = flag('h', "Calculate sampling distributions and significance tests");
    const Flag *quiet = flag('q', "Suppress progress messages");

    if (G_parser(argc, argv))
        return 1;
    try
    {
        char *mapset = G_find_vector(input->answer, mapset_option->answer ?
                                    mapset_option->answer : G_mapset());
        if (!mapset)
            throw std::runtime_error("Unable to find the input vector");

        if (!quiet->answer)
            std::fprintf(stderr, "Reading polygon connectivity and category labels\n");
        const PolygonAdjacency graph = observations(input->answer, mapset);

        std::optional<SpatialStatistics> observed;
        std::optional<SpatialHypothesis> tests;
        if (!matrix_only->answer)
        {
            observed = spatial_statistics(graph.values, graph.neighbors);
            if (hypothesis->answer)
                tests = spatial_hypothesis(graph.values, graph.neighbors, *observed);
        }

        std::ofstream file;
        if (file_option->answer)
        {
            file.open(file_option->answer);
            if (!file)
                throw std::runtime_error("Unable to open the autocorrelation report file");
        }
        std::ostream &output = file.is_open() ? static_cast<std::ostream &>(file) : std::cout;
        output << "SPATIAL AUTOCORRELATION REPORT\n"
               << "\tLocation: [" << G_location() << "]\n\tMapset: [" << mapset << "]\n"
               << "\tn=" << graph.values.size() << " labeled polygons in [" << input->answer << "]\n\n";
        if (observed)
            output << "\tGeary Ratio=" << observed->geary
                   << "\t\tMoran Coefficient=" << observed->moran << "\n\n";
        if (tests)
            print_distributions(output, *tests);
        if (connectivity->answer)
            print_matrix(output, graph.neighbors, false);
        if (weights->answer)
            print_matrix(output, graph.neighbors, true);
        if (!output.flush())
            throw std::runtime_error("Unable to write the autocorrelation report");
        if (file.is_open())
        {
            file.close();
            if (!file)
                throw std::runtime_error("Unable to finish the autocorrelation report");
        }
    }
    catch (const std::exception &error)
    {
        std::fprintf(stderr, "%s\n", error.what());
        return 1;
    }
    return 0;
}
