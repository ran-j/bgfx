template<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE Type, class Value>
struct alignas(void *) MeshPipelinePart
{
    D3D12_PIPELINE_STATE_SUBOBJECT_TYPE type = Type;
    Value value{};
};

static ID3D12PipelineState *createMeshPipeline(ID3D12Device *device, const D3D12_GRAPHICS_PIPELINE_STATE_DESC &graphics, const NativeMeshShader &shader)
{
    struct Pipeline
    {
        MeshPipelinePart<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_ROOT_SIGNATURE, ID3D12RootSignature *> root;
        MeshPipelinePart<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_MS, D3D12_SHADER_BYTECODE> mesh;
        MeshPipelinePart<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_PS, D3D12_SHADER_BYTECODE> pixel;
        MeshPipelinePart<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_BLEND, D3D12_BLEND_DESC> blend;
        MeshPipelinePart<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_SAMPLE_MASK, UINT> mask;
        MeshPipelinePart<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_RASTERIZER, D3D12_RASTERIZER_DESC> raster;
        MeshPipelinePart<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL, D3D12_DEPTH_STENCIL_DESC> depth;
        MeshPipelinePart<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_PRIMITIVE_TOPOLOGY, D3D12_PRIMITIVE_TOPOLOGY_TYPE> topology;
        MeshPipelinePart<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_RENDER_TARGET_FORMATS, D3D12_RT_FORMAT_ARRAY> targets;
        MeshPipelinePart<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL_FORMAT, DXGI_FORMAT> depthFormat;
        MeshPipelinePart<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_SAMPLE_DESC, DXGI_SAMPLE_DESC> samples;
    } pipeline;

    pipeline.root.value = graphics.pRootSignature;
    pipeline.mesh.value = {shader.bytecode, shader.size};
    pipeline.pixel.value = graphics.PS;
    pipeline.blend.value = graphics.BlendState;
    pipeline.mask.value = graphics.SampleMask;
    pipeline.raster.value = graphics.RasterizerState;
    pipeline.depth.value = graphics.DepthStencilState;
    pipeline.topology.value = graphics.PrimitiveTopologyType;
    pipeline.targets.value.NumRenderTargets = graphics.NumRenderTargets;
    bx::memCopy(pipeline.targets.value.RTFormats, graphics.RTVFormats, sizeof(graphics.RTVFormats));
    pipeline.depthFormat.value = graphics.DSVFormat;
    pipeline.samples.value = graphics.SampleDesc;

    ID3D12Device2 *pipelineDevice = nullptr;
    ID3D12PipelineState *result = nullptr;
    const D3D12_PIPELINE_STATE_STREAM_DESC stream{sizeof(pipeline), &pipeline};
    DX_CHECK(device->QueryInterface(IID_PPV_ARGS(&pipelineDevice)));
    const HRESULT status = pipelineDevice->CreatePipelineState(&stream, IID_PPV_ARGS(&result));
    pipelineDevice->Release();
    BGFX_FATAL(SUCCEEDED(status), Fatal::InvalidShader, "Mesh pipeline creation failed (0x%08x)", uint32_t(status));
    return result;
}
