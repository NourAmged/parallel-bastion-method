#include <iostream>
#include <omp.h>
#include <map>
#include <vector>
#include <cmath>
#include <bits/stdc++.h>
#include <chrono>

#define EPSILON 0.001
#define NUM_THREADS 6

double dynamic_function(double x, int t)
{
    return pow(x, 3) - x - 2 + 0.1 * sin(t + x);
}

double static_function(double x, int t)
{
    return pow(x, 3) - pow(x, 2) + 2;
    ;
}

double bisection(double a, double b, int t, int *iteration_counter, std::vector<double> *roots, std::vector<std::vector<double>> *intervals, double (*function)(double, int))
{

    *iteration_counter = 0;
    if (function(a, t) * function(b, t) >= 0)
    {
        std::cout << "No sign change in [" << a << ", " << b << "]\n";
        return NAN;
    }
    double step = (b - a) / NUM_THREADS;
    double root = NAN;
    bool found = false;

#pragma omp parallel num_threads(NUM_THREADS) shared(root, found, roots, intervals, iteration_counter)
    {
        int tid = omp_get_thread_num();
        double local_a = a + step * tid;
        double local_b = local_a + step;

        double fa = function(local_a, t);
        intervals->at(tid) = {local_a, local_b};

        if (fa * function(local_b, t) < 0)
        {
            double c = local_a;
            while ((local_b - local_a) >= EPSILON)
            {

#pragma omp cancellation point parallel
#pragma omp atomic
                (*iteration_counter)++;

                c = (local_a + local_b) / 2.0;
                double fc = function(c, t);

                if (std::fabs(fc) <= EPSILON)
                    break;

                if (fc * fa < 0)
                {
                    local_b = c;
                }
                else
                {
                    local_a = c;
                    fa = fc;
                }
            }
            roots->at(tid) = c;

#pragma omp critical
            {
                if (!found)
                {
                    root = c;
                    found = true;
                }
            }
#pragma omp cancel parallel
        }
    }

    double min_output = std::numeric_limits<double>::infinity();
    double best_root = NAN;

    for (double r : *roots)
    {
        if (!std::isnan(r))
        {
            double y = std::fabs(function(r, t));

            if (y < min_output)
            {
                min_output = y;
                best_root = r;
            }
        }
    }
    return best_root;
}

void dynamic_bisection(double a, double b, int *iteration_counter, double delta, int time, double (*function)(double, int))
{
    double prev_root = NAN;
    for (int t = 0; t < time; t++)
    {
        std::vector<double> roots(NUM_THREADS, NAN);
        std::vector<std::vector<double>> sub_intervals(NUM_THREADS, std::vector<double>(2, NAN));
        double root = bisection(a, b, t, iteration_counter, &roots, &sub_intervals, function);
        if (std::isnan(root))
        {
            a -= delta;
            b += delta;
            continue;
        }

        double center;
        if (!std::isnan(prev_root))
        {
            double velocity = root - prev_root;
            center = root + velocity;
            delta = std::max(std::abs(velocity) * 2.0, 0.1);
        }
        else
        {
            center = root;
        }
        std::map<std::string, double> itr = {{"a", a}, {"b", b}, {"t", (double)t}, {"root", root}};

        prev_root = root;
        a = center - delta;
        b = center + delta;
        for (int tid = 0; tid < roots.size(); tid++)
        {
            std::cout << "The interval  [" << sub_intervals[tid][0] << ", " << sub_intervals[tid][1] << "] At t = " << t << " thread ID: " << tid << "  root = " << roots[tid] << '\n';
        }
        std::cout << "The Root: " << itr["root"] << "\n\n";
        std::cout << "Output of function: " << function(root, t) << '\n';
        std::cout << "Total number of iteration at t " << t << " is " << *iteration_counter << "\n\n";
    }
}

void static_bisection(double a, double b, int *iteration_counter, double (*function)(double, int))
{
    std::vector<double> roots(NUM_THREADS, NAN);
    std::vector<std::vector<double>> intervals(NUM_THREADS, std::vector<double>(2, NAN));
    double root = bisection(a, b, 0, iteration_counter, &roots, &intervals, function);

    for (int tid = 0; tid < roots.size(); tid++)
    {
        std::cout << "The interval  [" << intervals[tid][0] << ", " << intervals[tid][1] << "] thread ID: " << tid << "  root = " << roots[tid] << '\n';
    }
    std::cout << "The Root: " << root << "\n\n";
    std::cout << "Output of function: " << function(root, 0) << '\n';
    std::cout << "Total number of iteration is " << *iteration_counter << "\n\n";
}

int main()
{
    double a = -100, b = 100;
    double delta = 1.0;
    int count = 0;
    int time = 10;

    std::cout << "========== Dynamic Function ==========" << '\n';

    auto start = std::chrono::steady_clock::now();

    dynamic_bisection(a, b, &count, delta, time, &dynamic_function);

    auto end = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed_seconds = end - start;

    std::cout << "Elapsed time: "
              << std::chrono::duration<double, std::milli>(elapsed_seconds).count()
              << " ms" << std::endl;

    std::cout << "==============================" << "\n\n";
    std::cout << "========== Static Function ==========" << '\n';

    start = std::chrono::steady_clock::now();

    static_bisection(a, b, &count, &static_function);

    end = std::chrono::steady_clock::now();

    elapsed_seconds = end - start;

    std::cout << "Elapsed time: "
              << std::chrono::duration<double, std::milli>(elapsed_seconds).count()
              << " ms" << std::endl;

    return 0;
}