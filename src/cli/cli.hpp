#pragma once

#include "core/color.hpp"

struct CliOptions {
	std::string input_file;
	std::string output_file;

	colors::Format from = colors::Format::RGB;
	colors::Format to = colors::Format::HSL;
};

int run_cli(int argc, char** argv);
