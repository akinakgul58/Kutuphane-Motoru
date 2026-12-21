#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <stddef.h>

void print_complexity_table(void);
void run_performance_benchmarks(void);
void benchmark_format_complexity_table(char *out, size_t out_size, int use_crlf);
void benchmark_format_performance_report(char *out, size_t out_size, int use_crlf);
void benchmark_format_full_report(char *out, size_t out_size, int use_crlf);

#endif