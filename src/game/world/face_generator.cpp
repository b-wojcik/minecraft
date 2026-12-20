#include "face_generator.h"

void addFrontFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
) {
    vertices.emplace_back(
        packValue(
            x, y, z + 1,
            0b110000u,
            0b00u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x + 1, y, z + 1,
            0b110000u,
            0b01u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x + 1, y + 1, z + 1,
            0b110000u,
            0b11u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x, y + 1, z + 1,
            0b110000u,
            0b10u,
            block
        )
    );

    indices.push_back(0 + indexOffset);
    indices.push_back(1 + indexOffset);
    indices.push_back(2 + indexOffset);

    indices.push_back(2 + indexOffset);
    indices.push_back(3 + indexOffset);
    indices.push_back(0 + indexOffset);
}

void addBackFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
) {
    vertices.emplace_back(
        packValue(
            x + 1, y, z,
            0b010000u,
            0b00u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x, y, z,
            0b010000u,
            0b01u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x, y + 1, z,
            0b010000u,
            0b11u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x + 1, y + 1, z,
            0b010000u,
            0b10u,
            block
        )
    );

    indices.push_back(indexOffset + 0);
    indices.push_back(indexOffset + 1);
    indices.push_back(indexOffset + 2);

    indices.push_back(indexOffset + 2);
    indices.push_back(indexOffset + 3);
    indices.push_back(indexOffset + 0);
}

void addLeftFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
) {
    vertices.emplace_back(
        packValue(
            x, y, z,
            0b000001u,
            0b00u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x, y, z + 1,
            0b000001u,
            0b01u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x, y + 1, z + 1,
            0b000001u,
            0b11u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x, y + 1, z,
            0b000001u,
            0b10u,
            block
        )
    );

    indices.push_back(indexOffset + 0);
    indices.push_back(indexOffset + 1);
    indices.push_back(indexOffset + 2);

    indices.push_back(indexOffset + 2);
    indices.push_back(indexOffset + 3);
    indices.push_back(indexOffset + 0);
}

void addRightFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
) {
    vertices.emplace_back(
        packValue(
            x + 1, y, z + 1,
            0b000011u,
            0b00u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x + 1, y, z,
            0b000011u,
            0b01u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x + 1, y + 1, z,
            0b000011u,
            0b11u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x + 1, y + 1, z + 1,
            0b000011u,
            0b10u,
            block
        )
    );

    indices.push_back(indexOffset + 0);
    indices.push_back(indexOffset + 1);
    indices.push_back(indexOffset + 2);

    indices.push_back(indexOffset + 2);
    indices.push_back(indexOffset + 3);
    indices.push_back(indexOffset + 0);
}

void addTopFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
) {
    vertices.emplace_back(
        packValue(
            x, y + 1, z + 1,
            0b001100u,
            0b00u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x + 1, y + 1, z + 1,
            0b001100u,
            0b01u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x + 1, y + 1, z,
            0b001100u,
            0b11u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x, y + 1, z,
            0b001100u,
            0b10u,
            block
        )
    );

    indices.push_back(indexOffset + 0);
    indices.push_back(indexOffset + 1);
    indices.push_back(indexOffset + 2);

    indices.push_back(indexOffset + 2);
    indices.push_back(indexOffset + 3);
    indices.push_back(indexOffset + 0);
}

void addBottomFace(
    std::vector<Vertex>& vertices, std::vector<uint32>& indices,
    int x, int y, int z,
    uint32 indexOffset,
    Block block
) {
    vertices.emplace_back(
        packValue(
            x, y, z,
            0b000100u,
            0b00u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x + 1, y, z,
            0b000100u,
            0b01u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x + 1, y, z + 1,
            0b000100u,
            0b11u,
            block
        )
    );

    vertices.emplace_back(
        packValue(
            x, y, z + 1,
            0b000100u,
            0b10u,
            block
        )
    );

    indices.push_back(indexOffset + 0);
    indices.push_back(indexOffset + 1);
    indices.push_back(indexOffset + 2);

    indices.push_back(indexOffset + 2);
    indices.push_back(indexOffset + 3);
    indices.push_back(indexOffset + 0);
}