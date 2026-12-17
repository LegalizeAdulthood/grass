/* main.c */
/*
	r.linear.regression
	the program has the following functions:
	conduct usual linear regression:
				y=a[0]x[0]+a[1],
                                y=a[0]x[0]+a[1]x[1]+a[2]
                               y=a[0]x[0]+a[1]x[1]+a[2]x[2]+a[4]
*/

#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>
#include "gis.h"
#include "regression.h"

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description =
        "Linear regression calculation from data stored in an ASCII file";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "ASCII file name of imagery to be regressed";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->description = "ASCII file name to hold regression results";
    if (G_parser(argc, argv))
        return EXIT_FAILURE;

    /* Read the original observations. */
    std::ifstream stream(input->answer);
    RegressionData data;
    if (!stream || !read_regression_data(stream, data))
        G_fatal_error("Invalid regression data in <%s>", input->answer);

    const std::size_t terms = data.variables + 1;
    const std::size_t count = data.observed.size();
    std::vector<double> design;
    design.reserve(count * terms);
    for (std::size_t row = 0; row < count; ++row) {
        const std::vector<double>::const_iterator start =
            data.predictors.begin() + row * data.variables;
        design.insert(design.end(), start, start + data.variables);
        design.push_back(1.0);
    }
    RegressionFit fit;
    if (!fit_regression(design, data.observed, fit))
        G_fatal_error("Cannot fit the linear regression model");

    FILE *report = fopen(output->answer, "w");
    if (!report)
        G_fatal_error("Cannot write regression report <%s>", output->answer);

    /* Report the right singular vectors and their pairwise products. */
    fprintf(report, "%zu variables\n%zu observations\n", data.variables, count);
    for (std::size_t i = 0; i < terms; ++i)
        for (std::size_t j = 0; j < terms; ++j)
            fprintf(report, "for check of v[%2zu][%2zu] = %12.4f\n",
                    i, j, fit.directions[i * terms + j]);
    for (std::size_t i = 0; i < terms; ++i)
        for (std::size_t j = 0; j < terms; ++j) {
            double dot = 0.0;
            for (std::size_t k = 0; k < terms; ++k)
                dot += fit.directions[k * terms + i] * fit.directions[k * terms + j];
            fprintf(report, "for i=%2zu and j=%2zu check summation of Vki*Vkj =%12.4f\n",
                    i, j, dot);
        }

    /* Compute the fitted values and the relative residual of each sample. */
    std::vector<double> predicted(count);
    for (std::size_t row = 0; row < count; ++row) {
        for (std::size_t j = 0; j < terms; ++j)
            predicted[row] += fit.coefficients[j] * design[row * terms + j];
        if (data.observed[row] != 0.0)
            fprintf(report, " epsilon/y for data i = %2zu is = %12.4f\n",
                    row, (data.observed[row] - predicted[row]) / data.observed[row]);
    }

    /* Report residual sums, coefficient variances, and correlation. */
    const RegressionSummary summary = summarize_regression(data.observed, predicted,
                                                            data.variables);
    for (FILE *destination : {stdout, report}) {
        for (std::size_t j = 0; j < terms; ++j) {
            fprintf(destination, "w[%2zu] = %12.4f\n", j, fit.singular_values[j]);
            fprintf(destination, "sigma[%1zu] **2 =%12.4f\n", j, fit.variance_factors[j]);
        }
        fprintf(destination, "SSresid = %12.4f\n", summary.residual_squares);
        fprintf(destination, "standard residiance = %16.10f\n",
                std::sqrt(summary.residual_squares / count));
        fprintf(destination, "mean y = %12.4f\n", summary.mean);
        fprintf(destination, "SSto = %12.4f\n", summary.sum_squares);
        fprintf(destination, "standard variance of y = %12.4f\n",
                std::sqrt(summary.sum_squares / count));
        if (summary.residual_squares > 0.0)
            fprintf(destination, "F = %12.4f\n",
                    (summary.sum_squares - summary.residual_squares) /
                    summary.residual_squares * count / data.variables);
        fprintf(destination, "standard deviation = %12.4f\n",
                std::sqrt(summary.residual_variance));
        fprintf(destination, "R ** 2 = %12.4f\n", summary.r_squared);
        fprintf(destination, "adjusted R ** 2 = %12.4f\n", summary.adjusted_r_squared);
        for (std::size_t j = 0; j < terms; ++j) {
            fprintf(destination, "a[%zu] = %.17g\n", j, fit.coefficients[j]);
            if (fit.singular_values[j] == 0.0)
                fprintf(destination, "   a[%zu] has w == 0\n", j);
        }
        fprintf(destination, "r = %g; r^2 = %g; t = %g\n", summary.correlation,
                summary.correlation * summary.correlation, summary.t_score);
    }
    return fclose(report) == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
