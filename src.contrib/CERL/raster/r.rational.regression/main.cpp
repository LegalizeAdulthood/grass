/* main.c */
/*
	'r.rational.regression'
	the program establishes RVI (Relaxation Vegetation Index) model
	using rational method of nonlinear regression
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
        "Rational regression calculation from data stored in an ASCII file";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "File name of imagery to be regressed";

    Option *coefficients = G_define_option();
    coefficients->key = "coefficients";
    coefficients->type = TYPE_STRING;
    coefficients->required = YES;
    coefficients->description = "File name to hold regression coefficients";

    Option *report_file = G_define_option();
    report_file->key = "report";
    report_file->type = TYPE_STRING;
    report_file->description = "File name to hold listing of results";
    static char default_report[] = "second.output";
    report_file->answer = default_report;

    Option *iterations = G_define_option();
    iterations->key = "niteration";
    iterations->type = TYPE_INTEGER;
    iterations->required = YES;
    iterations->description = "Number of iterations after the original fit";
    if (G_parser(argc, argv))
        return EXIT_FAILURE;

    const int iteration_count = atoi(iterations->answer);
    if (iteration_count < 0)
        G_fatal_error("The iteration count cannot be negative");
    std::ifstream input_stream(input->answer);
    RegressionData data;
    if (!input_stream || !read_regression_data(input_stream, data))
        G_fatal_error("Invalid regression data in <%s>", input->answer);
    input_stream.close();

    FILE *output = fopen(coefficients->answer, "w");
    if (!output)
        G_fatal_error("Cannot write coefficient file <%s>", coefficients->answer);
    FILE *report = fopen(report_file->answer, "w");
    if (!report)
        G_fatal_error("Cannot write regression report <%s>", report_file->answer);

    const std::size_t count = data.observed.size();
    const std::size_t n = data.variables;
    const std::size_t terms = 2 * n + 1;
    fprintf(report, "%zu variables\n%zu observations\n", n, count);
    std::vector<double> design(count * terms), predictions(count), residuals(count);
    std::vector<double> epsilon(count), previous(count);

    for (int iteration = 0;; ++iteration) {
        /* Linearize the rational model around the earlier residuals. */
        for (std::size_t row = 0; row < count; ++row) {
            for (std::size_t column = 0; column < n; ++column) {
                const double sample = data.predictors[row * n + column];
                design[row * terms + column] = sample;
                design[row * terms + n + column] =
                    sample * (epsilon[row] - data.observed[row]);
            }
            design[row * terms + 2 * n] = 1.0;
        }
        RegressionFit fit;
        if (!fit_regression(design, data.observed, fit))
            G_fatal_error("Cannot fit the rational regression model");

        /* Compute predicted values using a unit denominator intercept. */
        for (std::size_t row = 0; row < count; ++row) {
            double numerator = fit.coefficients[2 * n];
            double denominator = 1.0;
            for (std::size_t column = 0; column < n; ++column) {
                const double sample = data.predictors[row * n + column];
                numerator += fit.coefficients[column] * sample;
                denominator += fit.coefficients[n + column] * sample;
            }
            if (denominator == 0.0)
                G_fatal_error("Rational model has a zero denominator at sample %zu", row + 1);
            predictions[row] = numerator / denominator;
            residuals[row] = data.observed[row] - predictions[row];
        }

        /* Report the coefficients, goodness of fit and per-sample residuals. */
        const RegressionSummary summary = summarize_regression(data.observed, predictions, 2 * n);
        fprintf(output, "for iteration # %2d ----r^2 = %g; t = %g\n", iteration,
                summary.correlation * summary.correlation, summary.t_score);
        fprintf(output, "a0 = %.17g\n", fit.coefficients[2 * n]);
        for (std::size_t j = 0; j < n; ++j)
            fprintf(output, "a%zu = %.17g\n", j + 1, fit.coefficients[j]);
        fprintf(output, "b0 = 1.0\n");
        for (std::size_t j = 0; j < n; ++j)
            fprintf(output, "b%zu = %.17g\n", j + 1, fit.coefficients[n + j]);

        fprintf(report, "for iteration # %2d ------------\n", iteration);
        fprintf(report, "SSresid = %12.4f\n", summary.residual_squares);
        fprintf(report, "R ** 2 = %12.4f\n", summary.r_squared);
        if (summary.residual_squares > 0.0)
            fprintf(report, "F = %12.4f\n",
                    (summary.sum_squares - summary.residual_squares) /
                    summary.residual_squares * count / (2 * n));
        for (FILE *file : {stdout, report})
            fprintf(file, "r = %g; r^2 = %g; t = %g\n", summary.correlation,
                    summary.correlation * summary.correlation, summary.t_score);
        fprintf(report, "#, x[0], x[1],..., y(cal) diviation[y(ob)-y(cal)]\n");
        for (std::size_t i = 0; i < count; ++i) {
            fprintf(report, "%3zu", i + 1);
            for (std::size_t j = 0; j < n; ++j)
                fprintf(report, "%10.4f", data.predictors[i * n + j]);
            fprintf(report, "%10.4f %10.4f\n", predictions[i], residuals[i]);
        }
        if (iteration == iteration_count)
            break;
        epsilon.swap(previous);
        previous = residuals;
    }

    const int coefficients_status = fclose(output);
    const int report_status = fclose(report);
    return coefficients_status == 0 && report_status == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
