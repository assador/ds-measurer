#pragma once

#include <optional>
#include "core/color.hpp"

typedef struct _GtkWindow GtkWindow; // NOLINT
typedef struct _GdkTexture GdkTexture; // NOLINT

namespace platform {

std::optional<colors::RGBA> get_pixel_color(GtkWindow* window, int x, int y);
GdkTexture* get_region_texture(GtkWindow* window, int x, int y, int width, int height);

} // namespace platform
