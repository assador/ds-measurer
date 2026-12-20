#pragma once

#include "core/types.hpp"

struct CliOptions {
	std::string input_file;
	std::string output_file;

	ColorFormat from = ColorFormat::RGB;
	ColorFormat to = ColorFormat::HSL;
};

int run_cli(int argc, char** argv);
