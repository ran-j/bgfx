#pragma once

#include <bgfx/bgfx.h>

#define BGFX_CAPS_NATIVE_PASS UINT64_C(0x0000000800000000)
#define BGFX_CAPS_RAY_QUERY UINT64_C(0x0000001000000000)

#define BGFX_CAPS_MESH_SHADER UINT64_C(0x0000002000000000)

namespace bgfx
{
    constexpr uint8_t kNativePassMaxTextures = 12;
    constexpr uint16_t kNativePassMaxPayload = 256;

    struct NativeTextureBinding
    {
        TextureHandle handle;
        Access::Enum access;
    };

    struct NativePassContext
    {
        RendererType::Enum rendererType;
        void *device;
        void *commandList;
        void *completionFence;
        uint64_t completionValue;
        uint32_t frame;
        void *textures[kNativePassMaxTextures];
        uint8_t textureCount;
        uint64_t (*readIndexBufferAddress)(IndexBufferHandle handle);
    };

    struct NativeMeshShader
    {
        const void *bytecode;
        uint32_t size;
    };

    // The shader and its bytecode have static lifetime. Stream 1 supplies surface data, and the instance stream supplies transforms.
    void submitMesh(ViewId view, ProgramHandle material, const NativeMeshShader &shader, IndexBufferHandle topology, uint32_t groups, IndirectBufferHandle indirect = BGFX_INVALID_HANDLE, uint32_t indirectByteOffset = 0);

    using NativePassCallback = void (*)(const NativePassContext &context, const void *payload) noexcept;

    // API-thread only; payload bytes are copied into this frame. See docs/native-passes.md for resource lifetime and state rules.
    bool submitNativeRaster(ViewId view, FrameBufferHandle target, NativePassCallback callback, const void *payload, uint16_t payloadSize);
    bool submitNative(ViewId view, NativePassCallback callback, const void *payload, uint16_t payloadSize, const NativeTextureBinding *textures = nullptr, uint8_t textureCount = 0);
}
