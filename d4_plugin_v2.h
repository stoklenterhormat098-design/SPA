#pragma once
#include <stdint.h>
// Single exported entry point. All storage returned by the plugin must be static.
// All callbacks run on the game script thread after the game is ready.
struct D4PluginV2 {
    uint32_t version, size, intervalMs, requiredCount;
    const uint64_t *required;
    int (*start)(const void *api3, uint32_t engine);
    void (*step)(uint32_t uptimeMs);
};
using D4DescribeV2=const D4PluginV2* (*)();
static_assert(sizeof(D4PluginV2)==40,"D4 requires ARM64");
