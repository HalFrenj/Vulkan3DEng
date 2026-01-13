#version 450

// ===== Vertex Inputs =====
// 반드시 CPU VkVertexInputAttributeDescription 과 1:1 일치해야 함
layout(location = 0) in vec3 inPos;     // position
layout(location = 1) in vec3 inColor;   // color
layout(location = 2) in vec2 inUV;      // uv

// ===== Uniform Buffer =====
// binding = 0, type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER
layout(binding = 0) uniform UBO
{
    mat4 model;
    mat4 view;
    mat4 proj;
} ubo;

// ===== Outputs to Fragment Shader =====
layout(location = 0) out vec3 fragColor;
layout(location = 1) out vec2 fragUV;

void main()
{
    gl_Position =
        ubo.proj *
        ubo.view *
        ubo.model *
        vec4(inPos, 1.0);

    fragColor = inColor;
    fragUV    = inUV;
}