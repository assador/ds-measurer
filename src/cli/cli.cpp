#include "cli/cli.hpp"

#include <charconv>
#include <filesystem>
#include <fstream>
#include <format>
#include <iostream>
#include <regex>
#include <string>
#include <string_view>

namespace {

void print_help() {
	std::cout
		<< "Usage: ds-measurer [OPTIONS]\n"
		<< "\n"
		<< "Options:\n"
		<< "  -i, --input FILE    Input file (default: stdin)\n"
		<< "  -o, --output FILE   Output file (default: stdout)\n"
		<< "  -f, --from FORMAT   Input color format (rgb, hsl, hex)\n"
		<< "  -t, --to FORMAT     Output color format (rgb, hsl, hex)\n"
		<< "  -h, --help          Show this help\n"
	;
}

bool parse_format(std::string_view value, colors::Format& format) {
	if (value == "rgb") {
		format = colors::Format::RGB;
	} else if (value == "hsl") {
		format = colors::Format::HSL;
	} else if (value == "hex") {
		format = colors::Format::HEX;
	} else {
		return false;
	}
	return true;
}

std::string format_hsl(const colors::RGBA& color) {
	const colors::HSLA hsl = colors::rgb_to_hsl(color);

	auto fmt_num = [](double value) {
		std::string result = std::format("{:.3f}", value);
		if (result.find('.') != std::string::npos) {
			result.erase(result.find_last_not_of('0') + 1);
			if (result.back() == '.') {
				result.pop_back();
			}
		}
		return result;
	};

	return std::format(
		"hsl({} {}% {}%)",
		fmt_num(hsl.h),
		fmt_num(hsl.s * 100.0),
		fmt_num(hsl.l * 100.0)
	);
}

bool convert_rgb_to_hsl(const std::string& line, std::string& result) {
	static const std::regex pattern(
		R"(.*?(\d+)\D+(\d+)\D+(\d+).*)"
	);
	std::smatch match;

	if (!std::regex_match(line, match, pattern)) {
		return false;
	}

	int r{}, g{}, b{};

	auto parse_number = [](const std::ssub_match& match, int& value) {
		const std::string str = match.str();
		const auto [ptr, ec] = std::from_chars(
			str.data(),
			str.data() + str.size(),
			value
		);
		return ec == std::errc{} && ptr == str.data() + str.size();
	};

	if (
		!parse_number(match[1], r) ||
		!parse_number(match[2], g) ||
		!parse_number(match[3], b)
	) {
		return false;
	}
	if (r > 255 || g > 255 || b > 255) {
		return false;
	}

	colors::RGBA color {
		.r = r / 255.0,
		.g = g / 255.0,
		.b = b / 255.0
	};
	result = format_hsl(color);
	return true;
}

} // namespace

int run_cli(int argc, char** argv) {
	CliOptions options;

	// Parse arguments
	for (int i = 1; i < argc; ++i) {
		const std::string_view arg = argv[i];

		if (arg == "-h" || arg == "--help") {
			print_help();
			return 0;
		}

		if (
			arg == "-i" || arg == "--input" ||
			arg == "-o" || arg == "--output" ||
			arg == "-f" || arg == "--from" ||
			arg == "-t" || arg == "--to"
		) {
			if (i + 1 >= argc) {
				std::cerr << "Missing value for argument: " << arg << '\n';
				return 1;
			}

			const std::string_view value = argv[++i];

			if (arg == "-i" || arg == "--input") {
				options.input_file = value;
			} else if (arg == "-o" || arg == "--output") {
				options.output_file = value;
			} else if (arg == "-f" || arg == "--from") {
				if (!parse_format(value, options.from)) {
					std::cerr << "Unknown input format: " << value << '\n';
					return 1;
				}
			} else if (arg == "-t" || arg == "--to") {
				if (!parse_format(value, options.to)) {
					std::cerr << "Unknown output format: " << value << '\n';
					return 1;
				}
			}
		} else {
			std::cerr << "Unknown argument: " << arg << '\n';
			return 1;
		}
	}

	// Currently implemented conversion
	if (
		options.from != colors::Format::RGB ||
		options.to != colors::Format::HSL
	) {
		std::cerr << "Conversion is not implemented yet.\n";
		return 2;
	}

	// Open input
	std::ifstream input_file;
	if (!options.input_file.empty()) {
		input_file.open(options.input_file);
		if (!input_file) {
			std::cerr
				<< "Cannot open input file: "
				<< options.input_file
				<< '\n'
			;
			return 1;
		}
	}

	// Protect the input file from accidental truncation
	if (!options.input_file.empty() && !options.output_file.empty()) {
		std::error_code ec;

		const auto input_path =
			std::filesystem::absolute(options.input_file, ec).lexically_normal()
		;
		const auto output_path =
			std::filesystem::absolute(options.output_file, ec).lexically_normal()
		;
		if (!ec && input_path == output_path) {
			std::cerr << "Input and output files must be different.\n";
			return 1;
		}

		ec.clear();

		if (
			std::filesystem::equivalent(
				options.input_file, options.output_file, ec
			) &&
			!ec
		) {
			std::cerr << "Input and output files refer to the same file.\n";
			return 1;
		}
	}

	// Open output
	std::ofstream output_file;

	if (!options.output_file.empty()) {
		output_file.open(options.output_file);

		if (!output_file) {
			std::cerr
				<< "Cannot open output file: "
				<< options.output_file
				<< '\n'
			;
			return 1;
		}
	}

	std::istream& input = options.input_file.empty()
		? std::cin
		: input_file
	;
	std::ostream& output = options.output_file.empty()
		? std::cout
		: output_file
	;

	// Process input line by line
	std::string line;
	std::string result;

	while (std::getline(input, line)) {
		if (convert_rgb_to_hsl(line, result)) {
			output << result << '\n';
		}
	}

	if (input.bad() || !output) {
		std::cerr << "I/O error while processing files.\n";
		return 1;
	}

	return 0;
}
