#include <gltf2/glTF2.hpp>
#include <gltf2/Exceptions.hpp>
#include <gtest/gtest.h>

using namespace ::testing;

TEST(Materials, PreservesTextureFactorsAndDefaults) {
    const auto asset = gltf2::load("./models/TextureFactors.gltf");
    ASSERT_EQ(asset.materials.size(), 3u);
    EXPECT_EQ(asset.materials[0].normalTexture.texCoord, 1);
    EXPECT_FLOAT_EQ(asset.materials[0].normalTexture.scale, 0.25f);
    EXPECT_FLOAT_EQ(asset.materials[0].occlusionTexture.strength, 0.75f);
    EXPECT_FLOAT_EQ(asset.materials[1].normalTexture.scale, 1.f);
    EXPECT_FLOAT_EQ(asset.materials[1].occlusionTexture.strength, 1.f);
    EXPECT_FLOAT_EQ(asset.materials[2].normalTexture.scale, 0.f);
    EXPECT_FLOAT_EQ(asset.materials[2].occlusionTexture.strength, 0.f);
}

TEST(Main, Test0) {
    gltf2::Asset asset = gltf2::load("./models/TriangleWithoutIndices.gltf");

    // Asset
    ASSERT_EQ(asset.metadata.version, "2.0");
    ASSERT_EQ(asset.metadata.generator, "Manually converted to 2.0");


    // Scenes
    ASSERT_EQ(asset.scene, 0);
    ASSERT_EQ(asset.scenes.size(), 1);

    // Scene 0
    ASSERT_EQ(asset.scenes[0].name, "scene0");

    ASSERT_EQ(asset.scenes[0].nodes.size(), 1);
    ASSERT_EQ(asset.scenes[0].nodes[0], 0);


    // Nodes
    ASSERT_EQ(asset.nodes.size(), 1);

    // Node 0
    ASSERT_EQ(asset.nodes[0].name, "node0");

    ASSERT_EQ(asset.nodes[0].camera, -1);
    ASSERT_EQ(asset.nodes[0].children.size(), 0);
    ASSERT_EQ(asset.nodes[0].mesh, 0);
    ASSERT_EQ(asset.nodes[0].skin, -1);


    // Meshes
    ASSERT_EQ(asset.meshes.size(), 1);

    // Mesh 0
    ASSERT_EQ(asset.meshes[0].name, "mesh0");
    ASSERT_EQ(asset.meshes[0].primitives.size(), 1);

    // Primitive 0
    ASSERT_EQ(asset.meshes[0].primitives[0].mode, gltf2::Primitive::Mode::Triangles);
    ASSERT_EQ(asset.meshes[0].primitives[0].indices, -1);
    ASSERT_EQ(asset.meshes[0].primitives[0].material, -1);

    // Primitive 0 attributes
    ASSERT_EQ(asset.meshes[0].primitives[0].attributes.size(), 1);
    ASSERT_EQ(asset.meshes[0].primitives[0].attributes.count("POSITION"), 1);
    ASSERT_EQ(asset.meshes[0].primitives[0].attributes["POSITION"], 0);


    // Accessors
    ASSERT_EQ(asset.accessors.size(), 1);

    // Accessor 0
    ASSERT_EQ(asset.accessors[0].name, "");
    ASSERT_EQ(asset.accessors[0].bufferView, 0);
    ASSERT_EQ(asset.accessors[0].byteOffset, 0);
    ASSERT_EQ(asset.accessors[0].componentType, gltf2::Accessor::ComponentType::Float);
    ASSERT_EQ(asset.accessors[0].count, 3);
    ASSERT_EQ(asset.accessors[0].type, gltf2::Accessor::Type::Vec3);
    EXPECT_EQ(asset.accessors[0].min, (std::vector<double>{0, 0, 0}));
    EXPECT_EQ(asset.accessors[0].max, (std::vector<double>{1, 1, 0}));


    // BufferViews
    ASSERT_EQ(asset.bufferViews.size(), 1);

    // BufferView 0
    ASSERT_EQ(asset.bufferViews[0].name, "");
    ASSERT_EQ(asset.bufferViews[0].buffer, 0);
    ASSERT_EQ(asset.bufferViews[0].byteOffset, 0);
    ASSERT_EQ(asset.bufferViews[0].byteLength, 36);
    ASSERT_EQ(asset.bufferViews[0].target, gltf2::BufferView::TargetType::ArrayBuffer);


    // Buffer
    ASSERT_EQ(asset.buffers.size(), 1);

    // Buffer 0
    ASSERT_EQ(asset.buffers[0].byteLength, 36);
    ASSERT_EQ(asset.buffers[0].uri, "triangleWithoutIndices.bin");
    ASSERT_NE(asset.buffers[0].data, nullptr);

    uint8_t data[36] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f,
        0x00, 0x00, 0x00, 0x00
    };
    for (uint32_t i = 0; i < asset.buffers[0].byteLength; ++i) {
        ASSERT_EQ(asset.buffers[0].data[i], static_cast<char>(data[i]));
    }
}

TEST(AccessorBounds, PreservesComponentOrderAndPrecision) {
    const auto asset = gltf2::load("./models/AccessorBounds.gltf");
    ASSERT_EQ(asset.accessors.size(), 7u);
    EXPECT_EQ(asset.accessors[0].min, (std::vector<double>{0}));
    EXPECT_EQ(asset.accessors[0].max, (std::vector<double>{4294967295.0}));
    EXPECT_EQ(asset.accessors[1].min, (std::vector<double>{-2.5, 0, 3}));
    EXPECT_EQ(asset.accessors[1].max, (std::vector<double>{-2.5, 4, 8.25}));
    EXPECT_TRUE(asset.accessors[2].min.empty());
    EXPECT_EQ(asset.accessors[2].max, (std::vector<double>{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 2, 3, 4, 1}));
    EXPECT_TRUE(asset.accessors[3].min.empty());
    EXPECT_TRUE(asset.accessors[3].max.empty());
    EXPECT_EQ(asset.accessors[4].min, (std::vector<double>{0, 64, 128, 255}));
    EXPECT_TRUE(asset.accessors[4].max.empty());
    EXPECT_EQ(asset.accessors[5].min.size(), 4u);
    EXPECT_EQ(asset.accessors[6].max.size(), 9u);
}

TEST(AccessorBounds, RejectsInvalidArrayShape) {
    EXPECT_THROW(gltf2::load("./models/BoundNotArray.gltf"), gltf2::MisformattedExceptionNotArray);
    EXPECT_THROW(gltf2::load("./models/BoundWrongSize.gltf"), gltf2::MisformattedExceptionNotGoodSizeArray);
}

TEST(AccessorBounds, RejectsInvalidValues) {
    EXPECT_THROW(gltf2::load("./models/BoundNotNumeric.gltf"), gltf2::MisformattedExceptionNotNumber);
    EXPECT_THROW(gltf2::load("./models/BoundOverflow.gltf"), gltf2::MisformattedException);
}

TEST(AccessorBounds, RejectsInvertedComponent) {
    EXPECT_THROW(gltf2::load("./models/BoundInverted.gltf"), gltf2::MisformattedException);
}
