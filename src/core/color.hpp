#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <format>
#include <string>

namespace colors {

enum class Format : std::uint8_t { RGB, HSL, HEX };

struct RGBA {
	double r = 0.0;
	double g = 0.0;
	double b = 0.0;
	double a = 1.0;
};

struct HSLA {
	double h = 0.0;
	double s = 0.0;
	double l = 0.0;
	double a = 1.0;
};

inline HSLA rgb_to_hsl(double r, double g, double b, double a = 1.0) {
	double max_c = std::max({r, g, b});
	double min_c = std::min({r, g, b});
	double delta = max_c - min_c;

	double l = (max_c + min_c) / 2.0;
	double s = 0.0;
	double h = 0.0;

	if (delta > 0.00001) {
		s = (l <= 0.5) ? (delta / (max_c + min_c)) : (delta / (2.0 - max_c - min_c));

		if (max_c == r) {
			h = (g - b) / delta + (g < b ? 6.0 : 0.0);
		} else if (max_c == g) {
			h = (b - r) / delta + 2.0;
		} else {
			h = (r - g) / delta + 4.0;
		}
		h /= 6.0;
	}

	return HSLA { .h = h * 360.0, .s = s, .l = l, .a = a };
}

inline HSLA rgb_to_hsl(const RGBA& color) {
	return rgb_to_hsl(color.r, color.g, color.b, color.a);
}

inline std::string color_to_fmt_str(const RGBA& color) {
	HSLA hsl = rgb_to_hsl(color.r, color.g, color.b);

	auto to_byte = [](double v) {
		return std::clamp(static_cast<int>(std::round(v * 255.0)), 0, 255);
	};
	auto fmt_num = [](double v) {
		std::string s = std::format("{:.3f}", v);
		if (s.find('.') != std::string::npos) {
			s.erase(s.find_last_not_of('0') + 1);
			if (s.back() == '.') s.pop_back();
		}
		return s;
	};

	double r_b = color.r * 255.0;
	double g_b = color.g * 255.0;
	double b_b = color.b * 255.0;

	std::string hex_str = std::format(
		"#{:02x}{:02x}{:02x}",
		to_byte(color.r),
		to_byte(color.g),
		to_byte(color.b)
	);
	std::string rgb_bytes_str =
		std::format("rgb({} {} {})",
		fmt_num(r_b),
		fmt_num(g_b),
		fmt_num(b_b)
	);
	std::string rgb_percentages_str = std::format(
		"rgb({}% {}% {}%)",
		fmt_num(color.r * 100.0),
		fmt_num(color.g * 100.0),
		fmt_num(color.b * 100.0)
	);
	std::string hsl_str = std::format(
		"hsl({} {}% {}%)",
		fmt_num(hsl.h),
		fmt_num(hsl.s * 100.0),
		fmt_num(hsl.l * 100.0)
	);

	return std::format("{}\n{}\n{}\n{}", hex_str, rgb_bytes_str, rgb_percentages_str, hsl_str);
}

} // namespace colors
