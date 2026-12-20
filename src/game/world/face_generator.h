#pragma once

#include <vector>

#include "../../engine/data_types.h"
#include "world_constants.h"
#include "types/vertex.h"
#include "types/block.h"

constexpr uint32 packValue(
    uint32 x, uint32 y, uint32 z,
    uint32 normal,
    uint32 uv,
    uint32 blockType
    ) {
    return
        x << SHIFT_POS_X |
        y << SHIFT_POS_Y |
        z << SHIFT_POS_Z |
        normal << SHIFT_NORMAL |
        uv << SHIFT_UV_COORD |
        blockType << SHIFT_BLOCK_TYPE;
}

void addFrontFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
);

void addBackFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
);

void addLeftFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
);

void addRightFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
);

void addTopFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
);

void addBottomFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
);