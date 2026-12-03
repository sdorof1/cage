#define _POSIX_C_SOURCE 200809L

#include "config.h"

#include <drm_fourcc.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <wlr/interfaces/wlr_buffer.h>
#include <wlr/types/wlr_buffer.h>
#include <wlr/types/wlr_scene.h>
#include <wlr/util/log.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "splash.h"

struct cg_splash_buffer {
	struct wlr_buffer base;
	uint8_t *pixels;
	uint32_t format;
	size_t stride;
};

static void
splash_buffer_destroy(struct wlr_buffer *buffer)
{
	struct cg_splash_buffer *splash_buffer = wl_container_of(buffer, splash_buffer, base);
	stbi_image_free(splash_buffer->pixels);
	free(splash_buffer);
}

static bool
splash_buffer_begin_data_ptr_access(struct wlr_buffer *buffer, uint32_t flags, void **data, uint32_t *format,
				    size_t *stride)
{
	struct cg_splash_buffer *splash_buffer = wl_container_of(buffer, splash_buffer, base);
	if (flags & WLR_BUFFER_DATA_PTR_ACCESS_WRITE) {
		return false;
	}

	*data = splash_buffer->pixels;
	*format = splash_buffer->format;
	*stride = splash_buffer->stride;
	return true;
}

static void
splash_buffer_end_data_ptr_access(struct wlr_buffer *buffer)
{
}

static const struct wlr_buffer_impl splash_buffer_impl = {
	.destroy = splash_buffer_destroy,
	.begin_data_ptr_access = splash_buffer_begin_data_ptr_access,
	.end_data_ptr_access = splash_buffer_end_data_ptr_access,
};

struct wlr_scene_buffer *
splash_create(struct wlr_scene *scene, const char *path)
{
	int width, height;
	uint8_t *pixels = stbi_load(path, &width, &height, NULL, STBI_rgb_alpha);
	if (!pixels) {
		wlr_log(WLR_ERROR, "Failed to load splash image '%s': %s", path, stbi_failure_reason());
		return NULL;
	}

	struct cg_splash_buffer *splash_buffer = calloc(1, sizeof(*splash_buffer));
	if (!splash_buffer) {
		wlr_log(WLR_ERROR, "Failed to allocate splash image buffer");
		stbi_image_free(pixels);
		return NULL;
	}

	splash_buffer->pixels = pixels;
	splash_buffer->format = DRM_FORMAT_ABGR8888;
	splash_buffer->stride = (size_t)width * 4;
	wlr_buffer_init(&splash_buffer->base, &splash_buffer_impl, width, height);

	struct wlr_scene_buffer *scene_buffer = wlr_scene_buffer_create(&scene->tree, &splash_buffer->base);
	wlr_buffer_drop(&splash_buffer->base);
	if (!scene_buffer) {
		wlr_log(WLR_ERROR, "Failed to create splash scene buffer");
	}
	return scene_buffer;
}
