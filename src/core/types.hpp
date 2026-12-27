#pragma once

#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include "core/color.hpp"

enum class Orientation : std::uint8_t { Horizontal, Vertical };
enum class TextAlignH : std::uint8_t { Left, Center, Right };
enum class TextAlignV : std::uint8_t { Top, Baseline, Middle, Bottom };

enum class Mode : std::uint8_t { Measurements, Guides, ColorPicks };
enum class SwitchAction : std::uint8_t { On, Off, Toggle };

struct ColorScheme {
	static constexpr colors::RGBA default_text_back = { .r = 0.8, .g = 0.8, .b = 0.8, .a = 1 };
	static constexpr colors::RGBA default_text_basic = { .r = 0.0, .g = 0.0, .b = 0.0, .a = 0.75 };
	colors::RGBA main = { .r = 0.0, .g = 0.5, .b = 1.0, .a = 0.5 };
	colors::RGBA basic = { .r = 0.0, .g = 0.0, .b = 0.0, .a = 0.4 };
	colors::RGBA guide = { .r = 0.0, .g = 0.0, .b = 0.0, .a = 0.25 };
	colors::RGBA highlight = { .r = 0.0, .g = 0.5, .b = 1.0, .a = 1 };
	colors::RGBA text_main = { .r = 0.0, .g = 0.5, .b = 1.0, .a = 0.6 };
	colors::RGBA text_faded = { .r = 0.0, .g = 0.0, .b = 0.0, .a = 0.4 };
	colors::RGBA text_back = default_text_back;
	colors::RGBA text_basic = default_text_basic;
};

struct LabelState {
	bool show = true;
	bool show_back = true;
};

struct Point {
	int x = 0;
	int y = 0;

	Point(double dx, double dy)
		: x(static_cast<int>(std::round(dx)))
		, y(static_cast<int>(std::round(dy)))
	{}
	Point(int ix, int iy) : x(ix), y(iy) {}
	Point() = default;

	[[nodiscard]] double distance_to(const Point& other) const {
		return std::hypot(other.x - x, other.y - y);
	}
};

struct Box {
	int t = 0;
	int r = 0;
	int b = 0;
	int l = 0;
};

struct Rect {
	int x = 0;
	int y = 0;
	int w = 0;
	int h = 0;
};

struct SelectionGuideRule {
	std::vector<double> x;
	std::vector<double> y;
	bool show = false;
};

struct TextStyle {
	std::string font_family = "Sans";
	double font_size = 12.0;
};

struct TextOffset {
	double h{5.0}, v{5.0}, hs{3.0}, vs{3.0};
};

struct TextAlign {
	TextAlignH h{TextAlignH::Left}, hr{TextAlignH::Right};
	TextAlignV v{TextAlignV::Top}, vr{TextAlignV::Bottom};
};

struct LabelOpts {
	TextAlignH halign = TextAlignH::Left;
	TextAlignV valign = TextAlignV::Baseline;
	colors::RGBA color = ColorScheme::default_text_basic;
	colors::RGBA color_back = ColorScheme::default_text_back;
	Box padding = { .t = 0, .r = 3, .b = 1, .l = 3 };
	bool show_back = true;
};
